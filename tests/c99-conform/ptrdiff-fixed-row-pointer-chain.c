// covers: C99-6.5.6 C99-7.17
#include <stddef.h>
#include <stdio.h>

typedef int Row[3];
static Row rows[3] = { {2, 3, 5}, {7, 11, 13}, {17, 19, 23} };
static ptrdiff_t reverse(Row *p, Row *q) { return p - q; }

int main(void) {
    Row *p = rows + 2;
    ptrdiff_t step = reverse(rows, p);
    printf("%td %td %d %d\n", step, (rows + 3) - p, (*(p + step))[2], p[-1][1]);
    return 0;
}
