#include <stdio.h>

static int calls;
static int capture(int n) { ++calls; return n; }

static void visit(int rows, int cols) {
    typedef unsigned short Row[capture(cols)];
    Row first, second;
    int matrix[rows][capture(cols)];
    int (*p)[capture(cols)] = matrix;
    unsigned original = (unsigned)cols;
    ++cols;
    first[original - 1] = 13;
    second[original - 1] = 17;
    matrix[1][original - 1] = 19;
    p += 1;
    (*p)[original - 1] += 4;
    printf("%zu %zu %zu %zu %zu %u %u %d %d\n", sizeof(Row), sizeof first, sizeof second,
           sizeof matrix, sizeof *p, (unsigned)first[original - 1],
           (unsigned)second[original - 1], matrix[1][original - 1], calls);
}

int main(void) {
    visit(2, 3);
    visit(3, 5);
    return 0;
}
