#include <stdio.h>
#include <setjmp.h>
static jmp_buf g_jb;
static void bounce(int v) { longjmp(g_jb, v); }
int main(void) {
    volatile int step = 0;
    int r = setjmp(g_jb);
    if (r == 0) {
        step = 1;
        bounce(42);
    }
    printf("%d %d\n", step, r);
    return (step == 1 && r == 42) ? 0 : 1;
}
