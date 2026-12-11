// covers: C99-6.5.6
#include <stdio.h>

typedef int Plane[2][3];
static int read_pair(Plane *p, int plane, int row, int col) {
    return p[plane][row][col] + (int)(sizeof *p / sizeof (*p)[0][0]);
}

int main(void) {
    int data[2][2][3] = {{{1, 2, 3}, {4, 5, 6}}, {{7, 8, 9}, {10, 11, 12}}};
    printf("%d %d\n", read_pair(data, 0, 1, 0), read_pair(data, 1, 1, 2));
    return 0;
}
