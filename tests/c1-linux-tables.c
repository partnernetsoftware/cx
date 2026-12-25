/* The tables of the runtime that threads share: handlers of atexit, children of popen, the environment, the names of
   time zones. Each part has a race of a few instructions, so it runs in many children. */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

long __builtin_cx_thread_start(void *stack_top, void *tcb, unsigned *clear_tid,
                               void (*entry)(void *), void *arg);

enum { N = 4, STACK = 262144, GUARD = 16384 };
static unsigned long tcb[N][4];
static unsigned tid[N], go;
static int wrong, ran, stop, failed;

static void wait_go(void) { while (!__atomic_load_n(&go, __ATOMIC_ACQUIRE)) {} }
static void bad(void) { __atomic_fetch_add(&wrong, 1, __ATOMIC_ACQ_REL); }
static void run(void (*entry)(void *)) {
    static char *stack[N];
    __atomic_store_n(&go, 0, __ATOMIC_RELEASE);
    for (long i = 0; i < N; i++) {
        if (!stack[i]) stack[i] = mmap(0, STACK + GUARD, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        tcb[i][0] = (unsigned long)tcb[i];
        tcb[i][1] = (unsigned long)stack[i] + GUARD;
        tcb[i][2] = tcb[i][3] = 0;
        if (__builtin_cx_thread_start(stack[i] + GUARD + STACK - 256, tcb[i], &tid[i], entry, (void *)i) <= 0) { bad(); tid[i] = 0; }
    }
    __atomic_store_n(&go, 1, __ATOMIC_RELEASE);
    for (int i = 0; i < N; i++) while (__atomic_load_n(&tid[i], __ATOMIC_ACQUIRE)) {}
}

static void handler(void) { ran++; }
static void last(void) { _exit(wrong || ran != 31 ? 1 : 7); } /* the first one in is the last one out */
static void registers(void *p) {
    int n = (long)p == 3 ? 7 : 8;
    wait_go();
    for (int i = 0; i < n; i++) if (atexit(handler)) bad();
}
static void exits(void) {
    atexit(last);
    run(registers);
    exit(0);
}

/* The first thread in exit ends the process, after the handlers. */
static int *flag[1];
static void slow(void) { usleep(3000); *flag[0] = 1; }
static void calls_exit(void *p) { wait_go(); exit(7); }
static void exit_twice(void) {
    *flag[0] = 0;
    atexit(slow);
    run(calls_exit);
    _exit(1);
}

/* A handler of the thread that ends the process forks. In the child that thread is no owner: several threads call exit
 * there, one of them goes on with the handlers and the others wait. */
static void ends(void) { usleep(2000); ++*flag[0]; }
static void forks(void) {
    int status = 0, pid = fork();
    if (!pid) { *flag[0] = 0; run(calls_exit); _exit(1); }
    if (pid < 0 || waitpid(pid, &status, 0) != pid || !WIFEXITED(status) || WEXITSTATUS(status) != 7 || *flag[0] != 1) _exit(1);
}
static void exit_after_fork(void) {
    atexit(ends);
    atexit(forks);
    exit(7);
}

static void zones(void *p) {
    long id = (long)p;
    time_t at = id & 1 ? 1719835200 : 1704110400; /* July, January */
    struct tm tm;
    wait_go();
    if (!localtime_r(&at, &tm) || !tm.tm_zone || strcmp(tm.tm_zone, id & 1 ? "SUMMERTIME" : "WINTERTIME") || tm.tm_isdst != (id & 1)) bad();
}
static void zone_names(void) {
    setenv("TZ", "WINTERTIME3SUMMERTIME,M3.5.0,M10.5.0", 1);
    run(zones);
    time_t at = 1704110400;
    struct tm *tm = localtime(&at);
    _exit(wrong || !tm || strcmp(tm->tm_zone, "WINTERTIME") ? 1 : 7);
}

static void environment(void *p) {
    char name[32];
    wait_go();
    if ((long)p < 2) {
        for (int i = 0; i < 300; i++) {
            snprintf(name, sizeof name, "C1_T%ld_%d", (long)p, i % 40);
            if (setenv(name, "x", 1) || (i % 40 > 3 && unsetenv(name))) bad();
        }
        __atomic_fetch_add(&stop, 1, __ATOMIC_ACQ_REL);
    } else {
        while (__atomic_load_n(&stop, __ATOMIC_ACQUIRE) < 2) {
            const char *v = getenv("C1_FIXED");
            if (!v || strcmp(v, "value")) { bad(); break; }
        }
    }
}
static void variables(void) {
    char name[32];
    int left = 0;
    setenv("C1_AHEAD", "gone", 1);
    setenv("C1_FIXED", "value", 1);
    run(environment);
    for (int i = 0; i < 8; i++) {
        snprintf(name, sizeof name, "C1_T%d_%d", i / 4, i % 4);
        left += getenv(name) != 0;
    }
    _exit(wrong || left != 8 ? 1 : 7);
}

static void child(const char *what, int times, void (*part)(void)) {
    for (int i = 0; i < times && !wrong; i++) {
        int status = 0, got = 0, pid = fork();
        if (!pid) part();
        for (int t = 0; pid > 0 && !got && t < 5000; t++) if (!(got = waitpid(pid, &status, WNOHANG))) usleep(1000);
        if (pid > 0 && !got) kill(pid, SIGKILL);
        if (got == pid && pid > 0 && WIFEXITED(status) && WEXITSTATUS(status) == 7) continue;
        printf("FAIL %s %d: status=%x\n", what, i, status);
        fflush(stdout);
        wrong = 1;
    }
    failed |= wrong;
    wrong = 0;
}

#if !defined(__aarch64__) || defined(__TAPE__)
static void pipes(void *p) {
    char cmd[32], line[32];
    wait_go();
    for (int i = 0; i < 25; i++) {
        snprintf(cmd, sizeof cmd, "echo %ld-%d; exit %d", (long)p, i, i % 5);
        FILE *f = popen(cmd, "r");
        snprintf(cmd, sizeof cmd, "%ld-%d\n", (long)p, i);
        if (!f) { bad(); continue; }
        if (!fgets(line, sizeof line, f) || strcmp(line, cmd)) bad();
        int status = pclose(f);
        if (!WIFEXITED(status) || WEXITSTATUS(status) != i % 5) bad();
    }
}
/* One reader has the stream while its child is quiet; the others sleep and have to be woken. */
static FILE *quiet;
static void reads_quiet(void *p) {
    char line[8];
    wait_go();
    if (!fgets(line, sizeof line, quiet) || strcmp(line, "ab\n")) bad();
}
static void streams(void) {
    run(pipes);
    quiet = popen("sleep 0.05; echo ab; echo ab; echo ab; echo ab", "r");
    if (!quiet) _exit(1);
    run(reads_quiet);
    if (pclose(quiet)) bad();
    _exit(wrong ? 1 : 7);
}
#endif

int main(void) {
    fflush(stdout);
    child("atexit", 40, exits);
    flag[0] = mmap(0, 4096, PROT_READ | PROT_WRITE, 1 | MAP_ANONYMOUS, -1, 0);
    for (int i = 0; i < 5 && !failed; i++) {
        child("exit", 1, exit_twice);
        if (!*flag[0]) { puts("FAIL exit: a handler did not end"); failed = 1; }
    }
    child("exit after fork", 40, exit_after_fork);
    child("zone", 50, zone_names);
    child("environment", 10, variables);
#if !defined(__aarch64__) || defined(__TAPE__)
    child("popen", 2, streams);
#endif
    if (!failed) puts("C1_LINUX_TABLES PASS");
    return failed;
}
