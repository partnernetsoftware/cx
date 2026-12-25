/* Taking the range back gives main its own limit again.  tools/check-tape-foreign-stack.cx. */
#include <stdio.h>
void __builtin_cx_altstack(void *lo, void *hi);
static int depth(int n) {
    volatile char pad[256];
    pad[0] = (char)n;
    return depth(n + 1) + pad[0];
}
int main(void) {
    char alt[65536];
    __builtin_cx_altstack(alt, alt + sizeof alt);
    __builtin_cx_altstack(0, 0);
    printf("%d\n", depth(0));
    return 0;
}
