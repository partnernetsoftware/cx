#include <stdio.h>

typedef struct { char cell[2][3][5]; short after; } Volume;
static Volume global;
static char grid[2][3][5];

int main(void) {
    Volume v;
    char local[2][3][5];
    int i = 1;
    printf("%d %d %d %d\n", (int)sizeof local, (int)sizeof local[i],
           (int)sizeof(local[i][i]), (int)sizeof(local[i][i][i]));
    printf("%d %d %d %d\n", (int)sizeof v.cell, (int)sizeof(global.cell[i]),
           (int)sizeof v.cell[i][i], (int)sizeof(v.cell[i][i][i]));
    printf("%d %d\n", (int)sizeof grid[i], (int)sizeof global.after);
    return 0;
}
