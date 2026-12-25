/* The text of a formatter belongs to its call: threads that format at the same time, and a signal handler
   that formats while it interrupts a formatter, each get their own. Threads start with the private W2a entry. */
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

long __builtin_cx_thread_start(void *stack_top, void *tcb, unsigned *clear_tid,
                               void (*entry)(void *), void *arg);

enum { N = 4, TIMES = 4000, STACK = 262144, GUARD = 16384 };
static unsigned long tcb[N][4];
static unsigned tid[N], go;
static long wrong[N];
static int failed;

static char *stack[N];

static int start(int n, long size, void (*entry)(void *)) {
    go = 0;
    for (long i = 0; i < n; i++) {
        stack[i] = mmap(0, size + GUARD, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (stack[i] == MAP_FAILED) return 1;
        tcb[i][0] = (unsigned long)tcb[i];
        tcb[i][1] = (unsigned long)stack[i] + GUARD;
        tcb[i][2] = tcb[i][3] = 0;
        wrong[i] = 0;
        if (__builtin_cx_thread_start(stack[i] + GUARD + size, tcb[i], &tid[i], entry, (void *)i) <= 0) return 1;
    }
    __atomic_store_n(&go, 1, __ATOMIC_RELEASE);
    return 0;
}
static void finish(int n, long size) {
    for (int i = 0; i < n; i++) while (__atomic_load_n(&tid[i], __ATOMIC_ACQUIRE)) {}
    for (int i = 0; i < n; i++) munmap(stack[i], size + GUARD);
}
static int run(int n, long size, void (*entry)(void *)) {
    if (start(n, size, entry)) return 1;
    finish(n, size);
    return 0;
}

static void check(const char *what, int bad) {
    long sum = 0;
    for (int i = 0; i < N; i++) sum += wrong[i];
    if (!bad && !sum) return;
    printf("FAIL %s start=%d wrong=%ld\n", what, bad, sum);
    failed = 1;
}

static void wait_go(void) { while (!__atomic_load_n(&go, __ATOMIC_ACQUIRE)) {} }

static const double real[N] = {1.234567, 98765.4321, 0.000123, 5555555.5};
static const char *const fixed[N] = {"1.234567", "98765.432100", "0.000123", "5555555.500000"};
static const char *const mixed[N] = {"1.235e+00 1.2346", "9.877e+04 98765", "1.230e-04 0.000123", "5.556e+06 5.5556e+06"};
static const int whole[N] = {11, 2222, 333333, 44};
static const char *const word[N] = {"alpha", "beta", "gamma", "delta"};
static const char *const text[N] = {"a    11 alpha b", "b  2222 beta 8ae", "c 333333 gamma 51615", "d    44 delta 2c"};

static void fp(void *p) {
    long id = (long)p;
    char b[64];
    wait_go();
    for (int i = 0; i < TIMES; i++) {
        snprintf(b, sizeof b, "%f", real[id]);
        if (strcmp(b, fixed[id])) wrong[id]++;
    }
}
static void fp_other(void *p) {
    long id = (long)p;
    char b[64];
    wait_go();
    for (int i = 0; i < TIMES / 4; i++) {
        int n = snprintf(b, sizeof b, "%.3e %.5g", real[id], real[id]);
        if (n != (int)strlen(mixed[id]) || strcmp(b, mixed[id])) wrong[id]++;
    }
}
static void words(void *p) {
    long id = (long)p;
    char b[64];
    wait_go();
    /* short calls: several time slices, or two cores run one thread after the other */
    for (int i = 0; i < TIMES * 15; i++) {
        int n = snprintf(b, sizeof b, "%c %5d %s %x", (int)('a' + id), whole[id], word[id], whole[id]);
        if (n != (int)strlen(text[id]) || strcmp(b, text[id])) wrong[id]++;
    }
}
static int by_list(char *b, size_t n, const char *format, ...) {
    va_list ap;
    va_start(ap, format);
    int r = vsnprintf(b, n, format, ap);
    va_end(ap);
    return r;
}
static void list(void *p) {
    long id = (long)p;
    char b[64], want[64];
    strcpy(want, word[id]);
    strcat(want, " ");
    strcat(want, fixed[id]);
    wait_go();
    for (int i = 0; i < TIMES / 2; i++) {
        int n = by_list(b, sizeof b, "%s %f", word[id], real[id]);
        if (n != (int)strlen(want) || strcmp(b, want)) wrong[id]++;
    }
}

/* one thread on a stack of 64 KiB */
static void small(void *p) {
    char b[64];
    (void)p;
    snprintf(b, sizeof b, "%s %d %f", "x", 7, 2.5);
    if (strcmp(b, "x 7 2.500000")) wrong[0]++;
}

static int hits, hit_wrong;
static void on_signal(int sig) {
    char b[64];
    (void)sig;
    snprintf(b, sizeof b, "%.4f|%s|%d", 77.25, "handler", 12345);
    if (strcmp(b, "77.2500|handler|12345")) hit_wrong++;
    __atomic_fetch_add(&hits, 1, __ATOMIC_ACQ_REL);
}

/* sends the next signal when the last one was handled */
static void sender(void *p) {
    (void)p;
    wait_go();
    for (int i = 0; i < 500; i++) {
        kill(getpid(), SIGUSR1);
        while (__atomic_load_n(&hits, __ATOMIC_ACQUIRE) <= i) {}
    }
}
static void signals(void) {
    char b[64];
    memset(wrong, 0, sizeof wrong);
    signal(SIGUSR1, on_signal);
    if (start(1, STACK, sender)) { check("signal", 1); return; }
    while (__atomic_load_n(&hits, __ATOMIC_ACQUIRE) < 500) {
        memset(b, 0, sizeof b); /* a text that is only not written must not look right */
        snprintf(b, sizeof b, "%f %d", 98765.4321, 333333);
        if (strcmp(b, "98765.432100 333333")) wrong[0]++;
    }
    finish(1, STACK);
    wrong[1] = hit_wrong;
    check("signal", 0);
}

int main(void) {
    int bad = run(N, STACK, fp);
    check("%f", bad);
    bad = run(N, STACK, fp_other);
    check("%e %g", bad);
    bad = run(N, STACK, words);
    check("%c %d %s %x", bad);
    bad = run(N, STACK, list);
    check("vsnprintf", bad);
    memset(wrong, 0, sizeof wrong);
    bad = run(1, 65536, small);
    check("64 KiB", bad);
    signals();
    if (!failed) puts("C1_LINUX_FORMAT PASS");
    return failed;
}
