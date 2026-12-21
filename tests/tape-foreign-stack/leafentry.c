/* Leaf stack checks (2:cc): a leaf entered through its value goes through its checked entry.  A thread
 * Tape starts runs the leaf worker on a stack whose floor (TCB word 1) is at its top, so that check must
 * stop it with the named stack trap (exit 125); a leaf entered without its check would return and exit 0.
 * tools/check-tape-foreign-stack.cx. */
long __builtin_cx_thread_start(void *stack_top, void *tcb, unsigned *clear_tid, void (*entry)(void *), void *arg);
enum { STACK = 65536 };
static char stack[STACK] __attribute__((aligned(64)));
static unsigned long tcb[4];
static unsigned tid;
static void worker(void *arg) { *(volatile int *)arg = 1; }
int main(void) {
    static volatile int done;
    tcb[0] = (unsigned long)tcb;
    tcb[1] = (unsigned long)stack + STACK;
    if (__builtin_cx_thread_start(stack + STACK - 1024, tcb, &tid, worker, (void *)&done) <= 0) return 2;
    while (__atomic_load_n(&tid, __ATOMIC_ACQUIRE)) {}
    return done ? 0 : 3;
}
