#include <stdarg.h>
#include <stdio.h>
#include <string.h>
struct rec { long a, b, c; };
struct pair { double x, y; };
static int two(int a, int b) { return a * 10 + b; }
static double half(double a, float b) { return a / 2 + b; }
static float floats(float a, float b, float c) { return a + b * 10 + c * 100; }
static struct rec make(int a, double b) { struct rec r = {a, (long)(b * 4), a + 1}; return r; }
static struct pair pair(float a, double b) { struct pair r = {a, b}; return r; }
static int take(struct rec r, _Bool b) { return (int)(r.a + r.b * 10 + r.c * 100) + b; }
static int narrow(signed char a, unsigned short b, _Bool c) { return a * 100000 + b + c; }
static double many(int a, double b, int c, double d, int e, int f, int g, int h, int i, int j, float k, int l) {
    return a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7 + h * 8 + i * 9 + j * 10 + k * 11 + l * 12;
}
static int sum(int n, ...) {
    va_list ap;
    int s = 0;
    va_start(ap, n);
    while (n--) s = s * 10 + va_arg(ap, int);
    va_end(ap);
    return s;
}
static double fsum(const char *f, ...) {
    va_list ap;
    double s = 0;
    va_start(ap, f);
    for (; *f; f++) s = s * 10 + (*f == 'd' ? va_arg(ap, int) : va_arg(ap, double));
    va_end(ap);
    return s;
}
static void nothing(void) { puts("nothing"); }

typedef int (*two_ptr)(int, int);
typedef double (*half_ptr)(double, float);
typedef float (*floats_ptr)(float, float, float);
typedef struct rec (*make_ptr)(int, double);
typedef struct pair (*pair_ptr)(float, double);
typedef int (*take_ptr)(struct rec, _Bool);
typedef int (*narrow_ptr)(signed char, unsigned short, _Bool);
typedef double (*many_ptr)(int, double, int, double, int, int, int, int, int, int, float, int);
typedef int (*sum_ptr)(int, ...);
typedef double (*fsum_ptr)(const char *, ...);
typedef void (*nothing_ptr)(void);

static two_ptr p_two(void) { return two; }
static half_ptr p_half(int n) { return n ? half : 0; }
static floats_ptr p_floats(double d) { return d > 0 ? floats : 0; }
static make_ptr p_make(void) { return make; }
static pair_ptr p_pair(void) { return pair; }
static take_ptr p_take(struct rec r) { return r.a ? take : 0; }
static narrow_ptr p_narrow(void) { return narrow; }
static many_ptr p_many(void) { return many; }
static sum_ptr p_sum(int n, ...) { return n ? sum : 0; }
static fsum_ptr p_fsum(void) { return fsum; }
static nothing_ptr p_nothing(void) { return nothing; }
half_ptr later(void);

struct ops { int n; double (*h[2])(double, float); half_ptr one; int (*v)(int, ...); fsum_ptr fv; };

int main(void) {
    half_ptr h = half;
    sum_ptr v = sum;
    fsum_ptr fv = fsum;
    take_ptr k = take;
    two_ptr t = two;
    half_ptr row[2] = {half, half};
    struct rec r = {1, 2, 3};
    struct ops o = {1, {half, half}, half, sum, fsum}, *q = &o;

    /* after a floating, a variadic, a record and an integer signature */
    printf("%g %d\n", (*h)(3, 1), p_two()(1, 9));
    printf("%d\n", (*p_two())(1, 9));
    printf("%d\n", (*v)(2, 3, 4));
    printf("%g %g\n", p_half(1)(3, 1), (*p_half(1))(5, 1));
    printf("%d\n", (*k)(r, 7));
    printf("%d %g\n", p_two()(2, 3), p_floats(1)(1, 2, 3));
    printf("%d\n", (*t)(1, 2));
    printf("%g %g\n", p_floats(1.5)(1, 2, 3), (*p_floats(2))(3, 2, 1));
    printf("%g\n", (*fv)("dfd", 1, 2.0, 3));
    printf("%d %d\n", p_sum(1, 2.5)(3, 1, 2, 3), (*p_sum(1))(2, 4, 5));
    printf("%g\n", (*h)(3, 1));
    printf("%g %g\n", p_fsum()("dfdf", 1, 2.0, 3, 4.0), (*p_fsum())("fd", 1.5, 2));
    printf("%g %g\n", p_fsum()("dddddddddd", 1, 2, 3, 4, 5, 6, 7, 8, 9, 0), p_fsum()("fffffffff", 1., 2., 3., 4., 5., 6., 7., 8., 9.));
    printf("%d\n", p_sum(1)(10, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0));
    struct rec m = p_make()(5, 2);
    struct pair w = (*p_pair())(3, 4);
    printf("%ld %ld %ld %g %g %ld %g\n", m.a, m.b, m.c, w.x, w.y, p_make()(6, 1).b, p_pair()(1, 2).y);
    printf("%d %d\n", p_take(r)(r, 7), (*p_take(r))(m, 0));
    printf("%d %d\n", p_narrow()(300, 70000, 9), (*p_narrow())(-1, -1, 0));
    printf("%g %g\n", p_many()(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12), (*p_many())(1, 2.5, 3, 4.5, 5, 6, 7, 8, 9, 10, 11.5f, 12));
    printf("%g\n", later()(5, 1));
    (*h)(1, 1);
    p_nothing()();
    (*p_nothing())();
    printf("%g\n", p_half(p_two()(0, 1))(p_floats(1)(1, 2, 3), p_two()(0, 1)));

    /* an index with a signature of its own */
    printf("%g %g %g\n", o.h[o.n](3, 1), q->h[q->n](5, 1), (*q->h[q->n])(7, 1));
    printf("%g %g\n", row[o.n](3, 1), row[t(0, 1)](5, 1));
    printf("%g %g\n", row[p_two()(0, 1)](3, 1), (*row[o.v(1, 1)])(5, 1));
    printf("%g %d\n", (o.n ? h : q->one)(3, 1), (o.n ? v : o.v)(3, 1, 2, 3));
    return 0;
}

half_ptr later(void) { return half; }
