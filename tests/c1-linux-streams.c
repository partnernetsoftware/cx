/* One call on a stream is one unit for the threads of a program (POSIX flockfile, C11 7.21.2): lines that four threads
   write to one stream stay whole and none is lost, and four readers of one stream get each line once. The child of
   fork can use a stream that another thread was in, and a signal handler one that it interrupted. */
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

long __builtin_cx_thread_start(void *stack_top, void *tcb, unsigned *clear_tid,
                               void (*entry)(void *), void *arg);

enum { N = 4, TIMES = 1200, STACK = 262144, GUARD = 16384, LINE = 20 };
static unsigned long tcb[N][4];
static unsigned tid[N], go;
static int kind, lines, broken, failed, stop, hits, inside;
static FILE *file;
static char name[64];

static void wait_go(void) { while (!__atomic_load_n(&go, __ATOMIC_ACQUIRE)) {} }
static void begin(int n, void (*entry)(void *)) {
    static char *stack[N];
    go = 0;
    for (long i = 0; i < n; i++) {
        if (!stack[i]) stack[i] = mmap(0, STACK + GUARD, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        tcb[i][0] = (unsigned long)tcb[i];
        tcb[i][1] = (unsigned long)stack[i] + GUARD;
        tcb[i][2] = tcb[i][3] = 0;
        if (__builtin_cx_thread_start(stack[i] + GUARD + STACK - 256, tcb[i], &tid[i], entry, (void *)i) <= 0) { failed = 1; tid[i] = 0; }
    }
    __atomic_store_n(&go, 1, __ATOMIC_RELEASE);
}
static void finish(int n) { for (int i = 0; i < n; i++) while (__atomic_load_n(&tid[i], __ATOMIC_ACQUIRE)) {} }

static int tried, entered, unlocked_mode;
static void lock_reader(void *p) {
    (void)p;
    wait_go();
    __atomic_store_n(&tried, 1, __ATOMIC_RELEASE);
    int c = unlocked_mode ? getc_unlocked(file) : fgetc(file);
    __atomic_store_n(&entered, c, __ATOMIC_RELEASE);
}
static int wait_stream_flag(int *flag, int ms) {
    for (int i = 0; i < ms; i++) {
        int v = __atomic_load_n(flag, __ATOMIC_ACQUIRE);
        if (v) return v;
        usleep(1000);
    }
    return 0;
}

static void explicit_locks(void) {
    file = fopen(name, "w+");
    if (!file) { failed = 1; return; }
    if (fputs("ABC", file) < 0 || fseek(file, 0, SEEK_SET)) { failed = 1; fclose(file); return; }
    /* A recursive lock must still exclude ordinary stdio after its first release. */
    flockfile(file);
    flockfile(file);
    tried = entered = 0;
    unlocked_mode = 0;
    begin(1, lock_reader);
    int began = wait_stream_flag(&tried, 400);
    funlockfile(file);
    int early = wait_stream_flag(&entered, 100);
    funlockfile(file);
    int ended = wait_stream_flag(&entered, 400);
    if (!ended) exit(9); /* a missing release must not leave finish spinning */
    finish(1);
    if (!began || early || ended != 'A') { puts("FAIL explicit recursive stream lock"); failed = 1; }

    /* No other thread touches the buffer: getc_unlocked must not take the stream lock. */
    tried = entered = 0;
    unlocked_mode = 1;
    flockfile(file);
    begin(1, lock_reader);
    int unlocked = wait_stream_flag(&entered, 400);
    funlockfile(file);
    finish(1);
    if (unlocked != 'B' || fgetc(file) != 'C') { puts("FAIL unlocked stream read"); failed = 1; }
    fclose(file);
}

static int listed(FILE *f, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int n = vfprintf(f, fmt, ap);
    va_end(ap);
    return n;
}
/* KIND: a way to write a line; negative takes all of them in turn. The last three are for stdout. */
static void writer(void *p) {
    int id = (int)(long)p;
    char b[64];
    wait_go();
    for (int i = 0; i < TIMES; i++) {
        snprintf(b, sizeof b, "<%d %06d abcdefgh>\n", id, i);
        switch (kind == -1 ? (i + id) % 5 : kind == -2 ? (i + id) % 8 : kind) {
            case 0: fprintf(file, "<%d %06d %s>\n", id, i, "abcdefgh"); break;
            case 1: fputs(b, file); break;
            case 2: fwrite(b, 1, LINE, file); break;
            case 3: listed(file, "<%d %06d %s>%c", id, i, "abcdefgh", '\n'); break;
            case 4: fwrite(b, LINE, 1, file); break;
            case 5: printf("<%d %06d %s>\n", id, i, "abcdefgh"); break;
            case 6: b[LINE - 1] = 0; puts(b); break;
            default: fputs(b, stdout); if (i % 64 == 0) fflush(stdout);
        }
    }
}
static int whole(const char *b) { return strlen(b) == LINE && b[0] == '<' && !strcmp(b + 9, " abcdefgh>\n"); }
static void reader(void *p) {
    char b[64], word[16];
    int id, i, n = 0, bad = 0;
    (void)p;
    wait_go();
    while (n <= N * TIMES) {   /* fscanf stops for ever before a letter that does not fit, so that no end comes */
        if (kind == 0) { if (!fgets(b, sizeof b, file)) break; bad += !whole(b); }
        else if (kind == 1) { if (fread(b, 1, LINE, file) != LINE) break; b[LINE] = 0; bad += !whole(b); }
        else {
            int r = fscanf(file, " <%d %d %15s", &id, &i, word);
            if (r == EOF) break;
            bad += r != 3 || strcmp(word, "abcdefgh>") || id < 0 || id >= N || i < 0 || i >= TIMES;
        }
        n++;
    }
    __atomic_fetch_add(&lines, n, __ATOMIC_ACQ_REL);
    __atomic_fetch_add(&broken, bad, __ATOMIC_ACQ_REL);
}
static void check(const char *what) {
    static char seen[N][TIMES];
    char b[64];
    int n = 0, bad = 0;
    FILE *f = fopen(name, "r");
    if (!f) { failed = 1; return; }
    memset(seen, 0, sizeof seen);
    while (fgets(b, sizeof b, f)) {
        int id = b[1] - '0', i = atoi(b + 3);
        n++;
        if (!whole(b) || id < 0 || id >= N || i < 0 || i >= TIMES || seen[id][i]++) bad++;
    }
    fclose(f);
    if (n == N * TIMES && !bad) return;
    printf("FAIL %s %d: lines=%d bad=%d\n", what, kind, n, bad);
    failed = 1;
}

static void busy(void *p) {
    (void)p;
    wait_go();
    while (!__atomic_load_n(&stop, __ATOMIC_ACQUIRE)) fprintf(file, "%s %d\n", "a line of another thread", 12345);
}
static void forks(void) {
    file = fopen("/dev/null", "w");
    begin(1, busy);
    for (int i = 0; i < 30; i++) {
        int status = 0, got = 0, pid = fork();
        if (!pid) { _exit(fprintf(file, "%s\n", "child") == 6 && fprintf(stderr, "%s", "") == 0 ? 7 : 1); }
        for (int t = 0; pid > 0 && !got && t < 3000; t++) if (!(got = waitpid(pid, &status, WNOHANG))) usleep(1000);
        if (pid > 0 && !got) kill(pid, SIGKILL);   /* it waits for a thread that it does not have */
        if (pid < 0 || got != pid || !WIFEXITED(status) || WEXITSTATUS(status) != 7) {
            printf("FAIL fork %d: status=%x\n", i, status);
            failed = 1;
            break;
        }
    }
    __atomic_store_n(&stop, 1, __ATOMIC_RELEASE);
    finish(1);
    fclose(file);
}

static void on_signal(int sig) {
    (void)sig;
    if (inside) broken += ferror(file);
    else fprintf(file, "%s\n", "from the handler");
    __atomic_fetch_add(&hits, 1, __ATOMIC_ACQ_REL);
}
static void sender(void *p) {
    (void)p;
    wait_go();
    for (int i = 0; inside ? !__atomic_load_n(&stop, __ATOMIC_ACQUIRE) : i < 300; i++) {
        kill(getpid(), SIGUSR1);
        while (__atomic_load_n(&hits, __ATOMIC_ACQUIRE) <= i) {}
    }
}
/* a call of the handler on the stream of the call that it interrupts gives nothing back to the other threads */
static void mixed(void *p) {
    if ((long)p < 2) writer(p);
    else sender(p);
}
static void nested(void) {
    inside = 1;
    stop = hits = broken = kind = 0;
    file = fopen(name, "w");
    begin(3, mixed);
    writer((void *)2);
    writer((void *)3);
    __atomic_store_n(&stop, 1, __ATOMIC_RELEASE);
    finish(3);
    fclose(file);
    if (broken) failed = 1;
    check("nested");
}
static void signals(void) {
    file = fopen("/dev/null", "w");
    signal(SIGUSR1, on_signal);
    begin(1, sender);
    while (__atomic_load_n(&hits, __ATOMIC_ACQUIRE) < 300) fprintf(file, "%s %d\n", "main", 7);
    finish(1);
    fclose(file);
}

/* With no argument it also tests fork in a process with threads; an argument leaves that part out. */
int main(int argc, char **argv) {
    (void)argv;
    snprintf(name, sizeof name, "/tmp/c1-streams-%d", (int)getpid());
    explicit_locks();
    for (kind = -1; kind < 5; kind++) {
        file = fopen(name, "w");
        if (!file) return 2;
        begin(N, writer);
        finish(N);
        fclose(file);
        check("write");
    }
    /* one reader alone is done in less than a millisecond, so that a slow start of the others leaves no race: several times */
    for (int i = 0; i < 24 && !failed; i++) {
        kind = i % 3;
        lines = broken = 0;
        file = fopen(name, "r");
        begin(N, reader);
        finish(N);
        fclose(file);
        if (lines != N * TIMES || broken) { printf("FAIL read %d: lines=%d bad=%d\n", kind, lines, broken); failed = 1; }
    }
    int out = dup(1);
    file = stdout;
    for (kind = -2; kind < 8; kind++) {
        if (kind == -1) continue;
        fflush(stdout);
        int fd = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0600);
        dup2(fd, 1);
        close(fd);
        begin(N, writer);
        finish(N);
        fflush(stdout);
        dup2(out, 1);
        check("stdout");
    }
    if (argc < 2) forks();
    signals();
    nested();
    unlink(name);
    if (!failed) puts(argc < 2 ? "C1_LINUX_STREAMS PASS" : "C1_LINUX_STREAMS PASS fork=native-only");
    return failed;
}
