// covers: C99-6.5.3 6.7.5.2
#include <stdio.h>

static void inspect(int width) {
    int grid[2][width];
    int (*p)[width] = grid;
    int size = (int)(sizeof *p++ / sizeof(int));
    printf("%d %d\n", size, p == grid + 1);
}

int main(void) {
    inspect(3);
    inspect(7);
    return 0;
}
