/* GNU C: the size of a function is 1; a pointer to it and the result of a call have the sizes of their types. */
#include <stdio.h>

static int two(int a, int b) { return a * 10 + b; }
static double ten(void) { return 10; }

int main(void) {
    int (*p)(int, int) = two;
    short block(int);
    printf("%d %d %d %d %d\n", (int)sizeof(two), (int)sizeof two, (int)sizeof(*p), (int)sizeof *p, (int)sizeof(**p));
    printf("%d %d %d %d\n", (int)sizeof(p), (int)sizeof p, (int)sizeof(&two), (int)sizeof(&*p));
    printf("%d %d %d\n", (int)sizeof(two(1, 2)), (int)sizeof two(1, 2), (int)sizeof ten());
    printf("%d %d %d\n", (int)sizeof((two)), (int)sizeof(block), (int)sizeof(block(1)));
    printf("%d %d %d\n", (int)sizeof(__typeof__(two)), (int)sizeof(__typeof__(*p) *), (int)sizeof(__typeof__(p)));
    return 0;
}
