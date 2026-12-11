// covers: C99-6.7.5.2 C99-6.5.3
#include <stddef.h>
#include <stdio.h>

static int inspect(int r, int c, int data[r][c]) {
    int (*copy)[c] = data;
    size_t row = sizeof *copy / sizeof **copy;
    copy[1][c - 1] += 5;
    return (int)row * 100 + data[1][c - 1];
}

int main(void) {
    int rows = 3, cols = 4;
    int data[rows][cols];
    data[1][3] = 7;
    int result = inspect(rows, cols, data);
    printf("%d %zu %d\n", result, sizeof data / sizeof data[0][0], data[1][3]);
    return 0;
}
