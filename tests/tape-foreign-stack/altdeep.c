/* A handler that recurses without end on a named alternate stack stops with the named trap at the start of its
 * range; before, it went on into what lies below.  tools/check-tape-foreign-stack.cx. */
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
static int depth(int n) {
    volatile char pad[256];
    pad[0] = (char)n;
    return depth(n + 1) + pad[0];
}
static void h(int sig) { printf("%d\n", depth(sig)); }
int main(void) {
    stack();
    __builtin_cx_altstack(alt, alt + sizeof alt);
    on(SIGUSR1, h);
    raise(SIGUSR1);
    puts("no trap");
    return 0;
}
