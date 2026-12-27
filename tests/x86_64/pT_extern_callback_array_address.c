#include <stdio.h>
/* C99 6.5.3.2p3, 6.5.2.1p2: the address of an array of pointers, where the array is declared extern, in the forms that
 * need no type for it: the operand of a cast, of `*`, or in parentheses of a subscript. */
typedef int (*op)(int);
typedef struct { int x, y; int *to[2]; } point;

#define STEP(a, b) (int)((const char *)(a) - (const char *)(b))

static int one = 1;
point *known[2];

int main(void) {
    extern op table[3];
    extern op *rows[3];
    extern point *points[3];
    extern point *known[2];
    point where = {7, 9, {0, 0}};
    points[1] = &where;
    printf("%d %d %d\n", (int)(sizeof table / sizeof *table), (int)(sizeof *&table / sizeof *table),
           (int)(sizeof(&table)[0] / sizeof *table));
    printf("%d %d\n", STEP(&table, table), STEP((char *)&points + 1, points));
    printf("%d %d %d\n", (*&table)[1](4), (&table)[0][2](4), (*(&table))[one](4));
    printf("%d %d\n", STEP(*&table + 1, table) == (int)sizeof(op), STEP((&table)[1], table) == (int)sizeof table);
    printf("%d %d\n", (*(*&rows)[1])(4), (**&rows == &table[0]));
    printf("%d %d\n", (*&points)[1]->y, (&points)[0][one]->x);
    printf("%d %d\n", STEP((&points)[one], points) == (int)sizeof points, (*&points)[2] == 0);
    printf("%d %d\n", STEP(&points[1]->to, points[1]->to), _Generic(&known, point **: 1, default: 2));
    printf("%d\n", _Generic(*&points, point **: 1, default: 2));
    return 0;
}

static int add(int n) { return n + 1; }
static int twice(int n) { return n * 2; }
static int square(int n) { return n * n; }
op table[3] = {add, twice, square};
op *rows[3] = {&table[0], &table[1], &table[2]};
point *points[3];
