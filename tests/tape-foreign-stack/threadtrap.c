/* The stack trap on a thread Tape starts, while the main thread still runs: unbounded recursion on the
 * thread must end the whole process with the named trap (exit 125).  tools/check-tape-foreign-stack.cx. */
long __builtin_cx_thread_start(void *stack_top, void *tcb, unsigned *clear_tid, void (*entry)(void *), void *arg);
enum { STACK = 262144 };
static char stack[STACK] __attribute__((aligned(64)));
static unsigned long tcb[4];
static unsigned tid;
static int depth(int n) {
    volatile char pad[256];
    pad[0] = (char)n;
    return depth(n + 1) + pad[0];
}
static void worker(void *arg) {
    *(volatile int *)arg = depth(0);
}
int main(void) {
    static volatile int result;
    tcb[0] = (unsigned long)tcb;
    tcb[1] = (unsigned long)stack + 16384;
    if (__builtin_cx_thread_start(stack + STACK, tcb, &tid, worker, (void *)&result) <= 0) return 2;
    for (;;) {}
}
