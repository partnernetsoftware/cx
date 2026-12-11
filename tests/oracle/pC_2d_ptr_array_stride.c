#include <stdio.h>

static const char *const pairs[][2] = {
    {"aa", "bb"},
    {"cc", "dd"},
    {"ee", "ff"}
};

int main(void) {
    const char *grid[2][3] = {
        {"r0c0", "r0c1", "r0c2"},
        {"r1c0", "r1c1", "r1c2"}
    };
    int mat[3][4];
    int (*q[2])[4];
    mat[1][2] = 42;
    mat[2][3] = 99;
    q[0] = mat;
    q[1] = mat + 1;
    printf("%s %s %s %s %s %s\n",
           pairs[0][0], pairs[0][1], pairs[1][0], pairs[1][1], pairs[2][0], pairs[2][1]);
    printf("%s %s %s %s\n", grid[0][0], grid[0][2], grid[1][0], grid[1][2]);
    printf("%d %d\n", q[0][1][2], q[1][1][3]);
    return 0;
}
