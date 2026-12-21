/* A thread Tape starts that returns ends only itself: the main thread sees the kernel clear its TID and
 * goes on.  tools/check-tape-foreign-stack.cx. */
#include <stdio.h>
long __builtin_cx_thread_start(void *stack_top, void *tcb, unsigned *clear_tid, void (*entry)(void *), void *arg);
enum { STACK = 65536 };
static char stack[STACK] __attribute__((aligned(64)));
static unsigned long tcb[4];
static unsigned tid;
static void worker(void *arg) {
    *(volatile int *)arg = 42;
}
int main(void) {
    static volatile int seen;
    tcb[0] = (unsigned long)tcb;
    tcb[1] = (unsigned long)stack + 16384;
    if (__builtin_cx_thread_start(stack + STACK, tcb, &tid, worker, (void *)&seen) <= 0) return 2;
    while (__atomic_load_n(&tid, __ATOMIC_ACQUIRE)) {}
    printf("thread returned seen=%d main alive\n", seen);
    return 0;
}
