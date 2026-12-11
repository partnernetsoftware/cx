// covers: C99-6.5.3.4 C99-6.5.6 C99-6.7.5.3
#include <stddef.h>
#include <stdio.h>

typedef short Row[3];
static void scan(short (*)[3], Row *, short (* const)[3]);

static void scan(short (*p)[3], Row *q, short (* const first)[3]) {
    ptrdiff_t n = q - p;
    short (*next)[3] = 1 + first;
    ++p;
    p[1][1] += 2;
    printf("%td %zu %d %d %d\n", n, sizeof *p, (*next)[0], next[-1][2], (*q)[1]);
}

int main(void) {
    short a[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    scan(a, &a[2], a);
    return 0;
}
