/* While an alternate stack above the guard of the main stack is named, main keeps its own limit.
 * tools/check-tape-foreign-stack.cx. */
#include <stdio.h>
void __builtin_cx_altstack(void *lo, void *hi);
static int depth(int n) {
    volatile char pad[256];
    pad[0] = (char)n;
    return depth(n + 1) + pad[0];
}
int main(void) {
    char here;
    /* above main: main never enters it */
    __builtin_cx_altstack(&here + 256, &here + 512);
    printf("%d\n", depth(0));
    return 0;
}
