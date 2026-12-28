/* malloc, calloc, realloc and free from four threads, and fork while they run (plans/threads-design.md, D2): blocks
 * never overlap, calloc is zero, a block is freed by a thread that did not make it, and a child can use the heap.
 * -DHOST_THREADS: the threads come from the pthread_create of the host library. */
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#ifndef FAULT
#define FAULT 0           /* a child fails: 1 exits, 2 gets a signal, 3 has no process, 4 is not there to wait for */
#endif
enum { WORKERS = 4, SLOTS = 64, ROUNDS = 40000, FORKS = 60 };
struct block { unsigned long size, tag; };
static struct block *box[SLOTS];
static long bad[WORKERS], made[WORKERS], freed[WORKERS];
static int stop;
static FILE *note;           /* one stream for all: its lines stay whole */
static long noted[WORKERS];

static int intact(const struct block *b) {
    const unsigned char *p = (const unsigned char *)(b + 1);
    for (unsigned long i = 0; i < b->size; i++) if (p[i] != (b->tag & 255)) return 0;
    return 1;
}

static void churn(void *arg) {
    long id = (long)arg;
    unsigned long x = 88172645463325252UL + (unsigned long)id * 977;
    for (long i = 0; i < ROUNDS || !__atomic_load_n(&stop, __ATOMIC_ACQUIRE); i++) {
        x ^= x << 13; x ^= x >> 7; x ^= x << 17;
        if (!(i % 97)) { fprintf(note, "%ld %06lx %s\n", id, i & 0xffffff, "abcdefgh"); noted[id]++; }
        unsigned long size = x >> 40 & 127, tag = x >> 8;
        if (!(i & 1023)) size = 140000 + (x >> 40 & 65535); /* a mapping of its own */
        struct block *b;
        if (i & 1) {
            b = calloc(1, sizeof *b + size);
            for (unsigned long k = 0; b && k < sizeof *b + size; k++) if (((unsigned char *)b)[k]) { bad[id]++; break; }
        } else b = malloc(sizeof *b + size);
        if (!b) { bad[id]++; continue; }
        b->size = size; b->tag = tag;
        memset(b + 1, (int)(tag & 255), size);
        if (!(i % 7)) {
            struct block *q = realloc(b, sizeof *b + size * 2 + 1);
            if (!q) { bad[id]++; free(b); continue; }
            b = q;
            if (!intact(b)) bad[id]++;
        }
        made[id]++;
        b = __atomic_exchange_n(&box[x % SLOTS], b, __ATOMIC_ACQ_REL);
        if (b) { if (!intact(b)) bad[id]++; free(b); freed[id]++; }
    }
}

#ifdef HOST_THREADS
#include <dlfcn.h>
static unsigned long tid[WORKERS];
#if defined(__CX_CONTEXT_TABLE__)
/* What sys.foreignrun does for a thread of the host library: its stack and its arena are in the table of the compiler. */
struct entry { unsigned seq, epoch; int tid; unsigned long lo, hi, alo, ahi, ctx, self, block, guard; };
static struct entry entries[WORKERS];
static unsigned long context[WORKERS][8];
__attribute__((no_split_stack)) static struct entry *lookup(unsigned long at) {
    for (int i = 0; i < WORKERS; i++) if (at >= entries[i].lo && at < __atomic_load_n(&entries[i].hi, __ATOMIC_ACQUIRE)) return &entries[i];
    return 0;
}
__attribute__((no_split_stack)) static long no_altstack(void *lo, void *hi) { return lo || hi ? -1 : 0; }
static struct { struct entry *(*find)(unsigned long); long (*altstack)(void *, void *); unsigned long *hint, *epoch; } table;
__attribute__((constructor)) static void name_table(void) {
    table.find = lookup;
    table.altstack = no_altstack;
    __builtin_cx_contexts(&table);
}
__attribute__((no_split_stack)) static void *host_entry(void *arg) {
    struct entry *e = &entries[(long)arg];
    unsigned long here = (unsigned long)&arg;
    e->lo = here - 65536;
    e->guard = here - 65536 + 16384;
    e->ctx = (unsigned long)context[(long)arg];
    __atomic_store_n(&e->hi, here + 256, __ATOMIC_RELEASE);
    churn(arg);
    return 0;
}
#else
static void *host_entry(void *arg) { churn(arg); return 0; }
#endif
static int start(long i) {
    int (*create)(unsigned long *, const void *, void *(*)(void *), void *) =
        (int (*)(unsigned long *, const void *, void *(*)(void *), void *))dlsym(dlopen("libpthread.so.0", 2), "pthread_create");
    return create && create(&tid[i], 0, host_entry, (void *)i) == 0;
}
static void join(long i) {
    int (*wait)(unsigned long, void **) = (int (*)(unsigned long, void **))dlsym(dlopen("libpthread.so.0", 2), "pthread_join");
    wait(tid[i], 0);
}
#else
long __builtin_cx_thread_start(void *, void *, unsigned *, void (*)(void *), void *);
static unsigned long tcb[WORKERS][4];
static unsigned tid[WORKERS];
static char stack[WORKERS][65536] __attribute__((aligned(16)));
static int start(long i) {
    tcb[i][0] = (unsigned long)tcb[i];
    tcb[i][1] = (unsigned long)stack[i] + 16384;
    return __builtin_cx_thread_start(stack[i] + sizeof stack[i], tcb[i], &tid[i], churn, (void *)i) > 0;
}
static void join(long i) { while (__atomic_load_n(&tid[i], __ATOMIC_ACQUIRE)) usleep(100); }
#endif

static long now_ms(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1000 + t.tv_nsec / 1000000; }

int main(void) {
    int child_bad = 0, stuck = 0;
    long m = 0, f = 0, wrong = 0;
    char name[64], line[64];
    snprintf(name, sizeof name, "/tmp/c1a-heap-%d", (int)getpid());
    note = fopen(name, "w");
    if (!note) return 2;
    volatile unsigned long most = -1UL;
    errno = 0;
    if (malloc(most) || errno != ENOMEM) wrong++;
    errno = 0;
    if (calloc(most / 4, 8) || errno != ENOMEM) wrong++;
    for (int size = 100; size < 1000000; size += 500000) {
        char *p = calloc(1, size);
        p[size - 1] = 5;
        errno = 0;
        if (realloc(p, most) || errno != ENOMEM || p[size - 1] != 5) wrong++;
        free(p);
    }
    for (long i = 0; i < WORKERS; i++) if (!start(i)) { puts("C1A_LINUX_HEAP FAIL start"); return 2; }
    for (int i = 0; i < FORKS; i++) {
        pid_t pid = FAULT == 3 ? -1 : fork();
        if (pid == 0) {
            if (FAULT == 1) _exit(1);
            if (FAULT == 2) { signal(SIGTERM, SIG_DFL); kill(getpid(), SIGTERM); }
            char *p = malloc(1000), *q = calloc(1, 5000), *r = malloc(300000);
            if (!p || !q || !r || q[0] || q[4999]) _exit(1);
            memset(p, 7, 1000);
            free(p); free(q); free(r);
            _exit(42);
        }
        int st = 0, got = 0;
        if (FAULT == 4) waitpid(pid, &st, 0); /* nobody is left to wait for */
        long until = now_ms() + 3000;
        while (pid > 0 && !(got = waitpid(pid, &st, WNOHANG)) && now_ms() < until) usleep(1000);
        /* it waits for a lock that nobody holds; a child that ended, or was never there, is another failure */
        if (pid > 0 && got == 0) { stuck = 1; kill(pid, 9); }
        if (got <= 0 || !WIFEXITED(st) || WEXITSTATUS(st) != 42) { child_bad++; break; }
    }
    __atomic_store_n(&stop, 1, __ATOMIC_RELEASE);
    for (long i = 0; i < WORKERS; i++) join(i);
    for (int i = 0; i < WORKERS; i++) { m += made[i]; f += freed[i]; wrong += bad[i]; }
    fclose(note);
    note = fopen(name, "r");
    long torn = 0;
    while (note && fgets(line, sizeof line, note)) { torn--; if (strlen(line) != 18 || strcmp(line + 8, " abcdefgh\n")) torn += 1000000; }
    if (note) fclose(note);
    unlink(name);
    for (int i = 0; i < WORKERS; i++) torn += noted[i];
    for (int i = 0; i < SLOTS; i++) if (box[i]) { if (!intact(box[i])) wrong++; free(box[i]); f++; }
    if (wrong || torn || child_bad || m != f) { printf("C1A_LINUX_HEAP FAIL stuck=%d wrong=%ld torn=%ld children=%d made=%ld freed=%ld\n", stuck, wrong, torn, child_bad, m, f); return 1; }
    puts("C1A_LINUX_HEAP PASS");
    return 0;
}
