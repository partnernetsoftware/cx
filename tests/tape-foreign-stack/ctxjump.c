/* longjmp gives back the arena of the functions it leaves, in main and in a thread: 400 times 100000 bytes are more
 * than an arena has.  tools/check-tape-foreign-stack.cx. */
#include <setjmp.h>
#include <stdio.h>
#include <string.h>
long __builtin_cx_thread_start(void *stack_top, void *tcb, unsigned *clear_tid, void (*entry)(void *), void *arg);
enum { STACK = 262144 };
static char stack[STACK] __attribute__((aligned(64)));
static unsigned long tcb[4];
static unsigned tid;
static long seen[2];
struct job { jmp_buf back; int turns; long sum; };
static void leaves(struct job *j) {
    char some[j->turns + 1], big[100000];
    memset(big, 1, sizeof big);
    some[j->turns] = 1;
    j->sum += big[99999] + some[j->turns];
    longjmp(j->back, 1);
}
static void work(void *arg) {
    static struct job jobs[2];
    struct job *j = &jobs[(long)arg];
    char mine[5000];
    memset(mine, 7, sizeof mine);
    setjmp(j->back);
    if (j->turns < 400) { j->turns++; leaves(j); }
    for (int i = 0; i < 5000; i++) j->sum += mine[i] != 7;
    __atomic_store_n(&seen[(long)arg], j->sum, __ATOMIC_SEQ_CST);
}
int main(void) {
    tcb[0] = (unsigned long)tcb;
    tcb[1] = (unsigned long)stack + 16384;
    if (__builtin_cx_thread_start(stack + STACK, tcb, &tid, work, (void *)1) <= 0) return 2;
    work(0);
    while (__atomic_load_n(&tid, __ATOMIC_ACQUIRE)) {}
    printf("main=%ld thread=%ld\n", seen[0], seen[1]);
    return 0;
}
