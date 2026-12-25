// covers: C99-6.7.5.2
#include <stdio.h>
typedef void *Handle;
static int x = 5, y = 6;
static void *grid[2][3];
static struct { void *cell[2][3]; int tail; } record;
static void fill(void *cell[2][3]) { cell[1][2] = &x; }
int main(void) {
    void *local[2][3];
    local[0][2] = &x;
    local[1][0] = &y;
    printf("%d %d %d\n", (int)sizeof local, *(int *)local[0][2], *(int *)local[1][0]);
    fill(grid);
    printf("%d %d\n", (int)sizeof grid[0], *(int *)grid[1][2]);
    record.tail = 7;
    record.cell[1][2] = &y;
    printf("%d %d %d\n", (int)sizeof record, *(int *)record.cell[1][2], record.tail);
    static void *kept[1][2][3];
    kept[0][1][2] = &y;
    printf("%d %d\n", (int)sizeof kept, *(int *)kept[0][1][2]);
    const void *one[1][1];
    void **deep[2][3];
    Handle named[2][3] = {{0}};
    named[1][1] = &x;
    printf("%d %d %d\n", (int)sizeof one, (int)sizeof deep, *(int *)named[1][1]);
    return 0;
}
