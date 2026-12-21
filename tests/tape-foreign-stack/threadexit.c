/* exit() on a thread Tape starts, while the main thread still runs: the whole process must end with the
 * thread's code (exit_group), not only that thread.  tools/check-tape-foreign-stack.cx. */
#include <stdlib.h>
long __builtin_cx_thread_start(void *stack_top, void *tcb, unsigned *clear_tid, void (*entry)(void *), void *arg);
long __syscall6(long n, long a, long b, long c, long d, long e);
#if defined(__aarch64__)
enum { NR_WRITE = 64 };
#else
enum { NR_WRITE = 1 };
#endif
enum { STACK = 65536 };
static char stack[STACK] __attribute__((aligned(64)));
static unsigned long tcb[4];
static unsigned tid;
static void worker(void *arg) {
    (void)arg;
    __syscall6(NR_WRITE, 1, (long)"thread exit\n", 12, 0, 0);
    exit(7);
}
int main(void) {
    tcb[0] = (unsigned long)tcb;
    tcb[1] = (unsigned long)stack + 16384;
    if (__builtin_cx_thread_start(stack + STACK, tcb, &tid, worker, 0) <= 0) return 2;
    for (;;) {}
}
