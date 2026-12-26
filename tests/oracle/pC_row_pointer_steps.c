// covers: C99-6.5.6
/* ++, --, += and + move a pointer to an array by the whole array, also when the pointer is an element of an array or
   the array has two dimensions. sizeof *rows is the size of such a pointer. */
#include <stdio.h>

static int grid[6][100];
static int cube[6][3][20];
static char text[6][130];
static short pair[6][2][7];

static long far_from(const void *p, const void *base) { return (long)((const char *)p - (const char *)base); }

static int sum(int (*rows)[100], int n) {
    int s = 0;
    while (n--) s = s * 7 + (*rows++)[3];
    return s;
}

int main(void) {
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 100; j++) grid[i][j] = i * 1000 + j;
        for (int j = 0; j < 60; j++) cube[i][j / 20][j % 20] = i * 1000 + j;
        for (int j = 0; j < 130; j++) text[i][j] = (char)(i * 20 + j % 20);
        for (int j = 0; j < 14; j++) pair[i][j / 7][j % 7] = (short)(i * 100 + j);
    }

    int (*rows[3])[100];
    int k = 1;
    rows[0] = grid;
    rows[k] = grid + 2;
    rows[2] = &grid[5];
    rows[k]++;
    printf("%ld %d\n", far_from(rows[k], grid), rows[1][0][5]);
    ++rows[0];
    rows[2]--;
    --rows[2];
    printf("%ld %ld\n", far_from(rows[0], grid), far_from(rows[2], grid));
    int (*old)[100] = rows[0]++;
    printf("%ld %ld\n", far_from(old, grid), far_from(rows[0], grid));
    rows[0] += 2;
    rows[2] -= k;
    printf("%d %d %d\n", (*rows[0])[7], (*rows[2])[8], rows[k][-1][9]);
    printf("%d %ld\n", (*(rows[k] + 1))[4], (long)(rows[0] - rows[2]));
    printf("%d %d %d\n", (int)(sizeof rows / sizeof rows[0]), (int)sizeof *rows, (int)sizeof *rows[1]);
    printf("%d %d %d\n", (int)sizeof(*rows), (int)sizeof(rows[k]), (int)sizeof(*rows[k]));
    printf("%d\n", sum(rows[k], 2));

    char (*line[2])[130];
    line[1] = text;
    for (int i = 0; i < 4; i++) line[1]++;
    printf("%ld %d\n", far_from(line[1], text), (*line[1])[129]);

    int (*p)[3][20] = cube;
    p++;
    printf("%ld %d\n", far_from(p, cube), p[1][2][3]);
    p += k;
    printf("%ld %d\n", far_from(p, cube), (*p)[1][4]);
    printf("%d\n", (*p--)[2][5]);
    printf("%ld\n", far_from(p + 1, cube));
    printf("%ld\n", far_from(--p, cube));
    int (*q)[3][20] = &p[4];
    printf("%ld %d %d\n", (long)(q - p), **q[0], (*(p + 2))[0][1]);
    printf("%d %d %d\n", (int)sizeof *p, (int)sizeof **p, (int)sizeof ***p);

    short (*s)[2][7] = pair + 5;
    int total = 0;
    for (; s != pair; s--) total = total * 3 + (*s)[1][6];
    printf("%d\n", total);

    int (*cubes[2])[3][20];
    cubes[k] = cube;
    cubes[k]++;
    cubes[0] = cubes[k]++ + 1;
    printf("%ld %ld %d\n", far_from(cubes[0], cube), far_from(cubes[1], cube), cubes[1][1][2][19]);

    /* The length of an array of pointers does not limit an index into what an element points to. */
    int *cells[2];
    int last = 99;
    cells[0] = grid[3];
    cells[1] = grid[4];
    rows[0] = grid + 2;
    (*cells)[last] = 5;
    (**rows)[last] = 6;
    printf("%d %d %d %d\n", (*cells)[98], (**rows)[97], grid[3][99], grid[2][last]);
    printf("%d %d\n", (*(cells + 1))[last - 1], (**(rows + 1))[last - 2]);
    return 0;
}
