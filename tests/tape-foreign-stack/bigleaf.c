/* Leaf stack checks (2:cc), negative control: big() calls nothing but its frame exceeds the leaf
 * reserve, so it keeps its own stack check.  Each recursion level calls it with about 3 KiB more frame
 * than the recursion itself needs, so its check is the first to fail: the trap names big's line.
 * tools/check-tape-foreign-stack.cx. */
#include <stdio.h>
static int big(int x) {
    volatile char pad[3000];
    pad[x & 1023] = (char)x;
    return pad[x & 1023];
}
static int depth(int n) {
    return big(n) + depth(n + 1);
}
int main(void) {
    printf("%d\n", depth(0));
    return 0;
}
