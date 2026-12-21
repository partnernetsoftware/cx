/* Leaf stack checks (2:cc) on a thread Tape starts: the thread's stack floor also keeps the leaf
 * reserve, so unbounded recursion through the unchecked leaf() on that thread still stops with the
 * named stack trap (exit 125).  The thread runs on a .bss stack whose floor (TCB word 1) lies 16 KiB
 * above its low end.  tools/check-tape-foreign-stack.cx. */
#include <stdio.h>
long __builtin_cx_thread_start(void *stack_top, void *tcb, unsigned *clear_tid, void (*entry)(void *), void *arg);
enum { STACK = 262144 };
static char stack[STACK] __attribute__((aligned(64)));
static unsigned long tcb[4];
static unsigned tid;
static int leaf(int x) {
    volatile char pad[200];
    pad[0] = (char)x;
    return pad[0] + 1;
}
static int depth(int n) {
    return leaf(n) + depth(n + 1);
}
static void worker(void *arg) {
    *(volatile int *)arg = depth(0);
}
int main(void) {
    static volatile int result;
    tcb[0] = (unsigned long)tcb;
    tcb[1] = (unsigned long)stack + 16384;
    long child = __builtin_cx_thread_start(stack + STACK, tcb, &tid, worker, (void *)&result);
    if (child <= 0) return 2;
    for (;;) {}
}
