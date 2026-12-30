/* A large local of a handler is on the alternate stack. Where the range that __builtin_cx_altstack names has no room for it,
 * the program stops before a byte below the range changes. With an argument the local is variable. */
#include <signal.h>
#include <stdio.h>
#include <string.h>
void __builtin_cx_altstack(void *lo, void *hi);
static struct { char below[131072]; _Alignas(16) char alt[65536]; } area;
static volatile int fits;
static int use(char *p, int n) {
    memset(p, 1, (size_t)n);
    return p[n - 1];
}
static void fixed(int sig) { char x[90000]; fits = use(x, sizeof x) + (sig & 0); }
static void sized(int sig) { char x[sig * 0 + 90000]; fits = use(x, 90000); }
static void small(int sig) { char x[5000], y[sig * 0 + 5000]; fits += use(x, 5000) + use(y, 5000); }
static void on(int sig, void (*handler)(int)) {
    struct sigaction sa;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_ONSTACK;
    sa.sa_handler = handler;
    sigaction(sig, &sa, 0);
}
int main(int argc, char **argv) {
    (void)argv;
    stack_t ss;
    ss.ss_sp = area.alt;
    ss.ss_flags = 0;
    ss.ss_size = sizeof area.alt;
    sigaltstack(&ss, 0);
    __builtin_cx_altstack(area.alt, area.alt + sizeof area.alt);
    on(SIGUSR1, small);
    raise(SIGUSR1);
    if (fits != 2) { puts("small locals do not fit"); return 1; }
    on(SIGUSR1, argc > 1 ? sized : fixed);
    raise(SIGUSR1);
    printf("went on, below=%d\n", area.below[131071]);
    return 0;
}
