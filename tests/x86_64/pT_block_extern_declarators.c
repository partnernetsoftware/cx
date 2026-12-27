/* C99 6.7p1, 6.2.1p4: a declaration in a block may have several declarators of any form after a typedef name.  A name
 * whose declarator is not read keeps the type that the file gives it. */
#include <stdio.h>
typedef struct A { int x, y; } A;
typedef union { int i; double d; } U;
typedef struct Q Q;
typedef struct Op Op;
typedef int (*PF)(int);
typedef int M[2][3];
typedef M C[2];
typedef A AA[2];
typedef int F(int);
A ga = {1, 2};
AA pairs = {{1, 2}, {3, 4}};
A row[2] = {{3, 4}, {5, 6}};
U un = {7};
C cube = {{{1, 2, 3}, {4, 5, 6}}, {{7, 8, 9}, {10, 11, 12}}};
const A fixed = {8, 9};
static A made(int i, int d) { A a; a.x = i; a.y = i + d; return a; }
A mk(int i) { return made(i, 1); }
A mk2(int i) { return made(i, 2); }
static int next(int x) { return x + 1; }
PF get(void) { return next; }
F *step = next;
A *address(int i) { return &row[i]; }
Q *open_q(void);
int use(Q *);
int later(void);
A far(int);

static int functions(void) { extern A mk(int), mk2(int); return mk(4).y * 10 + mk2(4).y; }
static int function_first(void) {
    extern A mk(int), ga, *address(int);
    return mk(4).y * 100 + ga.y * 10 + address(1)->y;
}
static int object_first(void) { extern A ga, mk(int), row[2]; return ga.x * 100 + mk(6).y * 10 + row[1].x; }
static int pointers(void) { extern PF get(void), unused; return get()(4); }
static int incomplete(void) { extern Q *open_q(void), *open_q2(void); return use(open_q()); }
static int grouped(void) { extern A (mk)(int), (ga); return mk(4).y * 10 + ga.y; }
static int hidden(void) { char ga = 1; { extern A (ga), mk(int); return ga.y * 10 + mk(ga.x).y; } }
static int hidden_type(void) { typedef char row; { extern A (row)[2]; return row[1].y + (int)sizeof row; } }
static int hidden_rows(void) {
    char pairs = 1, step = 2;
    {
        extern AA pairs;
        extern F *step;
        return pairs[1].y * 10 + step(pairs[0].x) + (int)(sizeof pairs / sizeof *pairs);
    }
}
static int hidden_constant(void) {
    enum { ga = 5 };
    int r = ga;
    { extern A (ga); r = r * 10 + ga.y; }
    return r * 10 + ga;
}
static int twice(void) { extern A ga, ga, mk(int), mk(int); extern A ga; return ga.y * 10 + mk(2).y; }
static int longer(void) { extern A row[]; extern A row[2]; return (int)(sizeof row / sizeof row[0]) * 10 + row[1].y; }
static int qualified(void) { extern const A (fixed), fixed; extern U (un), un; return fixed.y * 10 + un.i; }
static int cubes(void) { extern C cube; extern M others[2][2]; return cube[1][0][2]; }
static int undefined(void) {
    extern A (*call)(A), many[2][3], none[0];
    extern PF table[2][3];
    extern Op op;
    return later();
}
static int attributes(void) {
    extern A far(int) __attribute__((const)), away __attribute__((aligned(16))), row[2];
    return far(4).y * 10 + row[0].x;
}
static int unseen(void) {
    extern A first(int), second(int), third;
    return first(1).y * 100 + second(1).y * 10 + third.x;
}

int main(void) {
    printf("%d %d %d %d\n", functions(), function_first(), object_first(), pointers());
    printf("%d %d %d %d\n", incomplete(), grouped(), hidden(), hidden_type());
    printf("%d %d %d %d %d\n", hidden_rows(), hidden_constant(), twice(), longer(), qualified());
    printf("%d %d %d %d\n", cubes(), undefined(), attributes(), unseen());
    return 0;
}
struct Q { int v; };
static struct Q q = {5};
Q *open_q(void) { return &q; }
int use(Q *p) { return p->v; }
struct Op { int k; };
Op op = {8};
A far(int i) { return made(i, 3); }
A away = {1, 4};
A first(int i) { return made(i, 4); }
A second(int i) { return made(i, 5); }
A third = {7, 0};
int later(void) { return op.k; }
