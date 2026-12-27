/* A function, or a pointer to one, returns a pointer to a function: that is called and told apart with its
 * own parameters. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef double (*mix)(double, int, float);
typedef int (*two)(int, double);
typedef mix pick_fn(int);
typedef double three_fn(double, int, float);
static double sum(double a, int b, float c) { return a * 100 + b * 10 + c; }
static double sub(double a, int b, float c) { return a - b - c; }
static int above(int k, double a) { return a > k; }
static mix pick(int n) { return n ? sum : sub; }
static two other(int n) { return n ? above : 0; }
static __typeof__(pick) again;
static mix again(int n) { return n ? sub : sum; }
typedef mix (*picker)(int);
static picker deep(int n) { return n ? pick : 0; }
struct box { picker p; picker q[2]; mix *row; pick_fn *t; };
static long long counts[sizeof(int)] = {5};
static mix by_result(two f) { return f(1, 2) ? sub : sum; }
typedef double (*lone)(float);
static double half(float x) { return x / 2; }
typedef double (*wide)(double);
static wide pick_wide(int n) { (void)n; return 0; }
static lone pick_lone(int n) { return n ? half : 0; }
struct both { mix (*x)(two), (*y)(int); };
static mix rows[3] = {sum, sub, sum};
static mix *row(int n) { return &rows[n]; }
static mix **more(void) { static mix *all[2] = {rows, rows + 1}; return all; }
static picker table[sizeof(two)] = {pick, again};
static double use(picker p, pick_fn t, mix *(*r)(int)) { return p(1)(1, 2, 3) + t(0)(1, 2, 3) * 1000 + (*r(1))(1, 2, 3) + r(1)[1](1, 2, 3); }
static int same(two (*x)(int), int n) { return x(n)(1, 2) + x(n)(3, 2) * 10; }
#define K(e) _Generic((e), mix: 1, two: 2, picker: 3, two (*)(int): 4, mix *(*)(int): 5, default: 0)
int main(int argc, char **argv) {
    (void)argv;
    struct box b = {pick, {again, pick}, rows, pick}, *o = &b;
    picker p = pick;
    __typeof__(p) q = again;
    __typeof__(p(1)) k = p(1);
    __typeof__(*o->row) *w = &o->row[1];
    static mix *mid = rows + 1;
    static mix *last = rows + 2;
    mix *(*r)(int) = row;
    mix **(*m)(void) = more;
    picker (*dp)(int) = deep;
    printf("%d %d %d %d %d %d %d\n", K(p), K(p(1)), K(other), K(other(1)), K(pick), K(r), K(*r(1)));
    printf("%d %d %d %d %d %d\n", K(o->p), K(o->p(1)), K(o->q[1](1)), K(table[0]), K(table[1](0)), K(o->t(1)));
    printf("%g %g %g %g\n", p(argc)(1, 2, 3), q(1)(1, 2, 3), (*p)(0)(1, 2, 3), (*p(1))(1, 2, 3));
    printf("%g %g %g %g\n", o->p(1)(1, 2, 3), o->q[0](1)(1, 2, 3), (*o->q[1])(1)(1, 2, 3), o->t(1)(1, 2, 3));
    printf("%g %g %g %g\n", k(1, 2, 3), (*w)(1, 2, 3), (*mid)(1, 2, 3), (*last)(1, 2, 3));
    printf("%g %g %g %g\n", (*r(1))(1, 2, 3), r(0)[1](1, 2, 3), (*m()[1])(1, 2, 3), (**m())(1, 2, 3));
    printf("%g %g\n", table[0](1)(1, 2, 3), (argc > 1 ? table[0] : table[1])(1)(1, 2, 3));
    printf("%g %d %g\n", use(pick, again, row), same(other, 1), deep(1)(1)(1, 2, 3) + (*dp)(1)(1)(1, 2, 3));
    wide (*v)(int) = pick_wide;
    lone (*l)(int) = pick_lone;
    printf("%g %d %d\n", l(1)(3), _Generic(l, mix (*)(int): 1, default: 0), _Generic(v, lone (*)(int): 1, default: 0));
    struct both c = {by_result, pick};
    printf("%g %g %d\n", c.x(above)(1, 2, 3), c.y(1)(1, 2, 3), _Generic(counts[0], long long: 1, long: 2, default: 0));
    return 0;
}
