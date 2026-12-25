/* The entry sp of a handler is on the named alternate stack, but its frame would leave it: the frame decides,
 * not the entry sp.  tools/check-tape-foreign-stack.cx. */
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
static char *sp;
static void where(int sig) { char here[1200]; here[0] = (char)sig; sp = here; }
static void h(int sig) { volatile char pad[2400]; pad[0] = (char)sig; pad[2399] = pad[0]; where(pad[2399]); }
int main(void) {
    stack();
    on(SIGUSR1, where);
    raise(SIGUSR1);
    __builtin_cx_altstack(sp - 64, alt + sizeof alt);
    on(SIGUSR1, h);
    raise(SIGUSR1);
    puts("no trap");
    return 0;
}
