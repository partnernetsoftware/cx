// covers: C99-6.5.3
/* C99 6.5.13/6.5.14: short circuit must guard both dereferences. */
#include <stdio.h>

static int test(int *p) {
    if (p && ++*p == 3) return 8;
    return !p || --*p == 4;
}

int main(void) {
    int x = 2, y = 4;
    int a = test(0);
    int b = test(&x);
    int c = test(&y);
    printf("%d %d %d %d %d\n", a, b, c, x, y);
    return 0;
}
