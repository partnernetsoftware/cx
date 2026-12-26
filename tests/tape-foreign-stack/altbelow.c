/* The entry sp of main is above the named alternate stack, not on it: main keeps its own limit and is not judged
 * by the start of the range.  tools/check-tape-foreign-stack.cx. */
#include <stdio.h>
void __builtin_cx_altstack(void *lo, void *hi);
static char alt[65536];
static int depth(int n) {
    volatile char pad[256];
    pad[0] = (char)n;
    return depth(n + 1) + pad[0];
}
int main(void) {
    __builtin_cx_altstack(alt, alt + sizeof alt);
    printf("%d\n", depth(0));
    return 0;
}
