/* A table of pointers to void without a length has nothing of the array types that came before it. */
#include <stdio.h>
static int y = 7, z = 8, w = 9;
static int (*rows[5])[7];
static char (*small[2])[3];
static short *grid[2][3];
static void *table[] = { &y, &z, &w };
int main(void) {
    void *local[] = { &w, &z, &y, &w };
    int n = 0;
    for (int i = 0; i < (int)(sizeof table / sizeof table[0]); i++) n = n * 10 + *(int *)table[i];
    printf("%d %d %d\n", (int)sizeof table, (int)sizeof table[0], n);
    n = 0;
    for (int i = 0; i < (int)(sizeof local / sizeof local[0]); i++) n = n * 10 + *(int *)local[i];
    printf("%d %d %d\n", (int)sizeof local, (int)sizeof local[0], n);
    printf("%d %d %d\n", (int)sizeof rows, (int)sizeof small, (int)sizeof grid);
    return rows[0] || small[0] || grid[0][0];
}
