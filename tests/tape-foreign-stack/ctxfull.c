/* A thread that needs more than its arena stops the program by name; it does not take from another arena.
 * tools/check-tape-foreign-stack.cx. */
#include <stdio.h>
long __builtin_cx_thread_start(void *stack_top, void *tcb, unsigned *clear_tid, void (*entry)(void *), void *arg);
enum { STACK = 262144 };
static char stack[STACK] __attribute__((aligned(64)));
static unsigned long tcb[4];
static unsigned tid;
static int deeper(int n) { char big[1 << 20]; big[n] = 1; return n == 20 ? 0 : deeper(n + 1) + big[n]; }
static void work(void *arg) { *(volatile int *)arg = deeper(0); }
int main(void) {
    static volatile int seen;
    tcb[0] = (unsigned long)tcb;
    tcb[1] = (unsigned long)stack + 16384;
    if (__builtin_cx_thread_start(stack + STACK, tcb, &tid, work, (void *)&seen) <= 0) return 2;
    while (__atomic_load_n(&tid, __ATOMIC_ACQUIRE)) {}
    printf("no trap %d\n", seen);
    return 0;
}
