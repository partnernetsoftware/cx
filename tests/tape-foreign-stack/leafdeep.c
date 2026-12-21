/* Leaf stack checks (2:cc): leaf() calls nothing and fits the leaf reserve, so its entry has no stack
 * check; the reserve its caller's check keeps below each frame covers it.  Unbounded recursion through
 * it on Tape's own (main) stack must still stop with the named stack trap (exit 125), never a bare
 * SIGSEGV.  tools/check-tape-foreign-stack.cx. */
#include <stdio.h>
static int leaf(int x) {
    volatile char pad[200];
    pad[0] = (char)x;
    return pad[0] + 1;
}
static int depth(int n) {
    return leaf(n) + depth(n + 1);
}
int main(void) {
    printf("%d\n", depth(0));
    return 0;
}
