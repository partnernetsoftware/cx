/* As kernel_signal_handler.c, where the number of the only system call is not known to the compiler. */
#include <signal.h>
#include <unistd.h>
#ifndef __UNISA__
long syscall(long, ...);
#define __syscall6(n, a, b, c, d, e, g) syscall(n, a, b, c, d, e, g)
#endif
struct action { void *handler; unsigned long flags; void *restorer; unsigned long mask; };
static void got(int sig) { _exit(sig == SIGUSR1 ? 0 : 1); }
static long call(long number, long a, long b, long c, long d) { return __syscall6(number, a, b, c, d, 0, 0); }
int main(void) {
    struct action a = {0};
    a.handler = (void *)got;
#ifdef __x86_64__
    a.flags = 0x04000000ul;
    if (call(13, SIGUSR1, (long)&a, 0, 8)) return 2;
#else
    if (call(134, SIGUSR1, (long)&a, 0, 8)) return 2;
#endif
    kill(getpid(), SIGUSR1);
    return 3;
}
