/* Subscripts of parenthesized expressions as store targets: assignment, compound assignment and
 * prefix increment.  The x86_64 legacy backend refuses them by name (CXM-group-subscript-store);
 * Tape and the arm64 legacy backend store through them. */
#include <stdio.h>

int main(void) {
    int a[4] = {1, 2, 3, 4};
    int *p = a;
    (&a[0])[2] = 7;
    (a + 1)[0] += 10;
    (p)[3] = 9;
    ++(&a[1])[2];
    printf("%d %d %d %d\n", a[0], a[1], a[2], a[3]);
    return 0;
}
