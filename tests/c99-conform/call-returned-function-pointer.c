// covers: C99-6.5.2.2
#include <stdio.h>

typedef int (*Op)(int);
static int triple(int x) { return 3 * x; }
static int shift(int x) { return x - 2; }
static Op select_op(int flip) { return flip ? triple : shift; }
static int invoke(Op op, int x) { return op(x); }

int main(void) {
    int a = select_op(0)(14);
    int b = invoke(select_op(1), 7);
    printf("%d %d\n", a, b);
    return 0;
}
