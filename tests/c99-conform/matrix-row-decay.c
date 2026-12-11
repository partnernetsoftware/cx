// covers: C99-6.3.2.1 C99-6.5.2.1 C99-6.5.6
#include <stdio.h>

static int sum(int a[][4]) { return a[0][1] + a[1][3]; }
int main(void) {
    int a[2][3][4] = {{{1, 2}, {3, 4}, {5, 6}},
                     {{7, 8}, {9, 10, 11, 12}, {13, 14}}};
    int (*p)[4] = a[1];
    int (*q)[4] = &a[1][2];
    int *cell = a[0][2];
    printf("%d %d %d %d %d\n", sum(a[1]), (int)(q - p), (*(q - 1))[2],
           cell[1], (int)sizeof *p);
    return 0;
}
