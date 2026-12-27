// covers: C99-6.5.6 C99-6.5.3
/* The type name of a pointer to a row of pointers to functions, written without a typedef, says the parameters of the
 * functions and the extent of the row. */
#include <stdio.h>

typedef int (*PF)(int);
static int up(int x) { return x + 1; }
static int twice(int x) { return x * 2; }
static PF pair[2] = {twice, up};
static PF grid[3][2] = {{up, twice}, {twice, up}, {up, up}};

#define NAMES(e) _Generic(e, int (*(*)[2])(int): 1, default: 0), _Generic(e, int (*(*)[2])(int *): 1, default: 0), \
    _Generic(e, int (*(*)[3])(int): 1, default: 0), _Generic(e, long (*(*)[2])(int): 1, default: 0)

int main(void) {
    PF (*row)[2] = grid;
    printf("%d %d %d %d\n", NAMES(&pair));
    printf("%d %d %d %d\n", NAMES(grid));
    printf("%d %d %d %d\n", NAMES(row + 1));
    printf("%d %d\n", (*&pair)[0](4), row[1][1](4));
    return 0;
}
