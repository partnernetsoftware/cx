// covers: C99-6.5.6
#include <stddef.h>

typedef int Row[4];

int main(void) {
    Row grid[3] = {{11, 12, 13, 14}, {21, 22, 23, 24}, {31, 32, 33, 34}};
    Row *base = grid;
    Row *last = 2 + base;
    ptrdiff_t span = last - base;
    ptrdiff_t reverse = base - last;
    if (span != 2 || reverse != -2) return 1;
    return (*last)[3] != 34;
}
