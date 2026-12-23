/* A variable hides the typedef of the same name: the forms that also parse as a cast or as another size. */
#include <stdio.h>

typedef short M;

static int minus(int M, int x) { return -(M) - x; }
static int plus(int M, int x) { return -(M) + x; }
static int size(unsigned char M) { return (int)sizeof(M); }
static int wide(double M) { return (int)sizeof(M); }
static int local(int x) { long M = x; return (int)sizeof(M); }

int main(void) {
    printf("%d %d %d %d %d\n", minus(6, 2), plus(6, 2), size(1), wide(2.5), local(1));
    return 0;
}
