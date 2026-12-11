// covers: C99-6.3.2.1 C99-6.5.2.1 C99-6.5.6 C99-6.7.5.3
#include <stddef.h>
#include <stdio.h>

static int visit(int (*p)[4], int (*end)[4], int k) {
    ptrdiff_t n = end - p;
    return (int)n * 100 + (*(p + k))[2] * 10 + (*--end)[0];
}

int main(void) {
    int a[3][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    printf("%d %d\n", visit(a, a + 3, 1), visit(&a[1], a + 3, 0));
    return 0;
}
