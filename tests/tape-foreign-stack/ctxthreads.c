/* Eight threads and main at the same time, each with locals too large for a frame and one with a variable size:
 * every thread has an arena of its own.  tools/check-tape-foreign-stack.cx. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
long __builtin_cx_thread_start(void *stack_top, void *tcb, unsigned *clear_tid, void (*entry)(void *), void *arg);
enum { THREADS = 8, STACK = 262144, LARGE = 20000 };
static int wrong, done;
static unsigned tid[THREADS];
static unsigned long tcb[THREADS][8] __attribute__((aligned(64)));
static int use(int me, int more) {
    char some[1000 + more], big[LARGE];
    int n = 0;
    memset(some, me, sizeof some);
    memset(big, me + 100, sizeof big);
    for (int i = 0; i < 1000 + more; i++) n += some[i] != me;
    for (int i = 0; i < LARGE; i++) n += big[i] != me + 100;
    return n != 0;
}
static void work(void *arg) {
    int n = 0;
    for (int i = 0; i < 200; i++) n += use((int)(long)arg, i);
    __atomic_fetch_add(&wrong, n != 0, __ATOMIC_SEQ_CST);
    __atomic_fetch_add(&done, 1, __ATOMIC_SEQ_CST);
}
int main(void) {
    int n = 0;
    for (int i = 0; i < THREADS; i++) {
        char *stack = malloc(STACK + 64);
        stack = (char *)(((unsigned long)stack + 63) & ~63UL);
        tcb[i][0] = (unsigned long)tcb[i];
        tcb[i][1] = (unsigned long)stack + 16384;
        if (__builtin_cx_thread_start(stack + STACK, tcb[i], &tid[i], work, (void *)(long)(i + 1)) <= 0) return 2;
    }
    for (int i = 0; i < 200; i++) n += use(20, i);
    while (__atomic_load_n(&done, __ATOMIC_SEQ_CST) < THREADS) {}
    printf("main=%d threads=%d\n", n != 0, wrong);
    return 0;
}
