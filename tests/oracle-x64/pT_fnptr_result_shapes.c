// covers: C99-6.5.2.2 C99-6.7.5.3
/* The return type of a pointer to function keeps its own shape: a pointer to an array, a pointer to such a pointer,
 * a pointer to a pointer to function. Arrays of pointers to callbacks still convert the arguments. */
#include <stdio.h>

typedef int row[2];
typedef row *row_pointer;
typedef int grid[2][3];
typedef grid *grid_pointer;
typedef int (*num)(int);
typedef num *(*pick)(int);
typedef row_pointer (*get)(int);
typedef char *(*str)(double, int);

static row rows[2] = {{11, 12}, {21, 22}};
static grid grids[2] = {{{1, 2, 3}, {4, 5, 6}}, {{7, 8, 9}, {10, 11, 12}}};
static char text[8] = "abcdef";
static int one(int a) { return a + 1; }
static int two(int a) { return a + 2; }
static num nums[2] = {one, two};
static row_pointer get_row(int i) { return &rows[i]; }
static grid_pointer get_grid(int i) { return &grids[i]; }
static num *get_num(int i) { return &nums[i]; }
static char *at(double d, int i) { return text + i + (int)d; }

struct box { get g; get v[2]; pick p; pick w[2]; };

static int param(get f, get h) {
    row_pointer a = f(1), b = (*h)(0);
    return (*a)[0] + (*b)[1];
}

int main(void) {
    row_pointer (*f)(int) = get_row;
    row_pointer r = f(1);
    get g = get_row;
    printf("%d %d\n", (*r)[0], (*r)[1]);
    r = (*f)(0);
    printf("%d\n", (*r)[1]);
    r = g(1);
    printf("%d\n", (*r)[1]);
    r = (*g)(0);
    printf("%d\n", (*r)[0]);

    grid_pointer (*h)(int) = get_grid;
    grid_pointer m = h(1);
    printf("%d\n", (*m)[1][2]);
    m = (*h)(0);
    printf("%d\n", (*m)[1][0]);

    pick p = get_num;
    num *q = p(1);
    printf("%d\n", (*q)(1));
    q = (*p)(0);
    printf("%d\n", q[1](1));

    struct box b = {get_row, {get_row, get_row}, get_num, {get_num, get_num}}, *o = &b;
    r = b.g(1);
    printf("%d\n", (*r)[0]);
    r = (*o->v[1])(1);
    printf("%d\n", (*r)[1]);
    r = o->v[0](0);
    printf("%d\n", (*r)[1]);
    q = b.p(1);
    printf("%d\n", (*q)(4));
    q = o->w[1](1);
    printf("%d\n", (*q)(4));
    q = (*o->w[0])(0);
    printf("%d\n", (*q)(4));

    str s = at, *table[2];
    table[0] = &s;
    table[1] = &s;
    puts((*table[1])(1.5, 2));
    str *t = table[0];
    puts((*t)(2.0, 1));
    printf("%d\n", param(get_row, get_row));
    return 0;
}
