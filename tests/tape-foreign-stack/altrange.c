/* A signal handler on a sigaltstack whose range __builtin_cx_altstack names, in a program with one thread:
 * a large local and calls below it, a leaf handler, a handler on a stack outside the range, and, when the range is taken back, more stack than the range
 * had.  Each bound is evaluated once.  tools/check-tape-foreign-stack.cx, both back ends. */
#include <signal.h>
#include <stdio.h>
void __builtin_cx_altstack(void *lo, void *hi);
static _Alignas(16) char alt[65536];
static void on(int sig, void (*handler)(int)) {
    struct sigaction sa;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_ONSTACK;
    sa.sa_handler = handler;
    sigaction(sig, &sa, 0);
}
static void stack(void) {
    stack_t ss;
    ss.ss_sp = alt;
    ss.ss_flags = 0;
    ss.ss_size = sizeof alt;
    sigaltstack(&ss, 0);
}
static int bounds;
static char *bound(char *p) { bounds++; return p; }
static volatile long large, leaf, other, cleared;
static int use(volatile char *p, int n) {
    volatile char pad[512];
    pad[0] = p[n];
    return n ? pad[0] + use(p, n - 1) : pad[0];
}
static void on_large(int sig) {
    char big[20000];
    for (int i = 0; i < 20000; i++) big[i] = (char)(i % 100);
    long sum = 0;
    for (int i = 19900; i < 20000; i++) sum += big[i];
    large = sum + use(big, 0) + (sig != SIGUSR1);
}
static void on_leaf(int sig) { leaf = sig == SIGUSR2; }
static void on_other(int sig) { char p[64] = {0}; other = use(p, 4) == 0 && sig == SIGUSR1; }
static void on_deep(int sig) { char p[64] = {0}; cleared = use(p, 40) == 0 && sig == SIGUSR1; }
int main(void) {
    stack();
    __builtin_cx_altstack(bound(alt), bound(alt + sizeof alt));
    on(SIGUSR1, on_large);
    raise(SIGUSR1);
    on(SIGUSR2, on_leaf);
    raise(SIGUSR2);
    /* the handler is on another stack below the range: no limit is known */
    __builtin_cx_altstack(alt + sizeof alt, alt + sizeof alt + 4096);
    on(SIGUSR1, on_other);
    raise(SIGUSR1);
    /* a range too small for on_deep, then none */
    __builtin_cx_altstack(alt + sizeof alt - 16384, alt + sizeof alt);
    __builtin_cx_altstack(0, 0);
    on(SIGUSR1, on_deep);
    raise(SIGUSR1);
    printf("once=%d large=%ld leaf=%ld other=%ld cleared=%ld\n", bounds, large, leaf, other, cleared);
    return 0;
}
