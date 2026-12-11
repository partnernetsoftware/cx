// covers: C99-6.5.6 C99-6.7.5.2
#include <stdio.h>

typedef int Row[3];

int main(void) {
    Row table[4] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
    Row *p = table;
    Row *a = p++;
    Row *b = ++p;
    p += 1;
    p -= 2;
    int *cell = p[0];
    int *next = cell + 1;
    printf("%d %d %d %d %d %d\n", a[0][2], b[0][2], (*p)[1],
           (int)(b - table), (int)sizeof(*p), *next);
    return 0;
}
