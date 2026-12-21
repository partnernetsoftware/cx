/* Leaf stack checks (2:cc): cmp() is a leaf whose function value is taken after its body, so qsort enters
 * it through a pointer and it keeps its own stack check.  A sort must still be right, and unbounded
 * recursion that sorts at every level must stop with the named stack trap (exit 125).
 * tools/check-tape-foreign-stack.cx. */
#include <stdio.h>
#include <stdlib.h>
static int cmp(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}
static int sorted(int n) {
    int v[4] = {n + 3, n, n + 2, n + 1};
    qsort(v, 4, sizeof v[0], cmp);
    if (v[0] != n || v[1] != n + 1 || v[2] != n + 2 || v[3] != n + 3) exit(3);
    return v[0] + sorted(n + 1);
}
int main(void) {
    printf("%d\n", sorted(0));
    return 0;
}
