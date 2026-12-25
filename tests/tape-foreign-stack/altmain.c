/* A named alternate stack inside the main stack, above its guard: a handler that fits runs, main goes on with its
 * own limit, and the range can be taken back.  tools/check-tape-foreign-stack.cx. */
#include <signal.h>
#include <stdio.h>
void __builtin_cx_altstack(void *lo, void *hi);
enum { ALT = 32768 };
/* the alternate stack is a part of the main stack, 128 KiB below main */
static void deliver(char *lo, void (*handler)(int)) {
    stack_t ss;
    struct sigaction sa;
    ss.ss_sp = lo;
    ss.ss_flags = 0;
    ss.ss_size = ALT;
    sigaltstack(&ss, 0);
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_ONSTACK;
    sa.sa_handler = handler;
    sigaction(SIGUSR1, &sa, 0);
    raise(SIGUSR1);
}
static char *below(char *here) { return (char *)(((unsigned long)here - 131072) & ~15ul); }
static int use(int n) {
    volatile char pad[1024];
    pad[0] = (char)n;
    return n ? use(n - 1) + pad[0] - (char)n : pad[0];
}
static volatile int fits, cleared;
static void h(int sig) { fits = use(8) == 0 && sig == SIGUSR1; }
static void deep(int sig) { cleared = use(40) == 0 && sig == SIGUSR1; }
int main(void) {
    char here;
    char *lo = below(&here);
    __builtin_cx_altstack(lo, lo + ALT);
    deliver(lo, h);
    int own = use(60) == 0;
    __builtin_cx_altstack(0, 0);
    deliver(lo, deep);
    printf("fits=%d main=%d cleared=%d\n", fits, own, cleared);
    return 0;
}
