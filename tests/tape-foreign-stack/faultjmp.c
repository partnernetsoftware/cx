/* longjmp out of a handler entered by a fault in the function that called setjmp.  The signal frame covers the
   stack just below that function, where its call of setjmp had kept the return address (arm64). */
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
static jmp_buf back;
static volatile long bad = 16;
static void out(int s) { longjmp(back, s); }
static int probe(void) {
    int j = setjmp(back);
    if (!j) *(volatile int *)bad = 1;
    return j;
}
int main(void) {
    struct sigaction a;
    a.sa_handler = out; a.sa_flags = SA_NODEFER; sigemptyset(&a.sa_mask);
    sigaction(SIGSEGV, &a, 0);
    int first = probe(), second = probe();
    printf("first=%d second=%d\n", first, second);
    return first != SIGSEGV || second != SIGSEGV;
}
