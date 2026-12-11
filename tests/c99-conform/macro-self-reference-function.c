// covers: C99-6.10.3.1 C99-6.10.3.4
#include <stdio.h>

static int twice(int x) { return x + x; }
#define twice(x) (twice(x) + 1)
#define INDIRECT twice
#define APPLY(f, x) f(x)
int main(void) {
    int a = twice(3), b = APPLY(INDIRECT, 4), c = twice(twice(2));
    int d = (twice)(5);
    printf("%d %d %d %d\n", a, b, c, d);
    return 0;
}
