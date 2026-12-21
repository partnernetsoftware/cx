/* Control for tools/check-tape-foreign-stack.cx: unbounded recursion on Tape's own (main) stack must
 * still stop with the named stack trap (exit 125), even though other stacks are not limited. */
#include <stdio.h>
static int depth(int n) {
    volatile char pad[256];
    pad[0] = (char)n;
    return depth(n + 1) + pad[0];
}
int main(void) {
    printf("%d\n", depth(0));
    return 0;
}
