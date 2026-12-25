/* `__typeof__(f) *` points to the function f. An operand that only names, calls or casts a function on its way to a
 * pointer gives that pointer, and the star makes a pointer to it. */
#include <stdio.h>

typedef double (*real)(double);
static double half(double x) { return x / 2; }
static double twice(double x) { return x * 2; }
static real reals[2] = {half, twice};
static real pick(int k) { return reals[k]; }
static real (*g_pick)(int) = pick;
static real held = twice;
static struct { real f; } s = {half};

int main(void) {
    __typeof__(half) *a = half;
    __typeof__((half)) *b = twice;
    __typeof__(*half) *c = half;
    __typeof__(*held) *d = twice;
    __typeof__((*(held))) *e = half;
    __typeof__(*pick) *f = pick;
    __typeof__(*g_pick) *g = pick;
    __typeof__(*reals[1]) *h = twice;
    __typeof__(*pick(0)) *i = half;
    printf("%g %g %g %g %g %g\n", a(3), b(3), c(3), d(3), e(3), h(3));
    printf("%g %g %g\n", f(0)(3), g(1)(3), i(3));

    __typeof__(pick(0)) *p = &reals[0];
    __typeof__((*g_pick)(0)) *q = &reals[1];
    __typeof__(g_pick(0)) *r = reals;
    __typeof__((real)half) *t = &reals[1];
    __typeof__((0, half)) *u = &reals[0];
    __typeof__(&half) *v = &reals[1];
    __typeof__(1 ? half : twice) *w = &held;
    __typeof__(held) *x = &held;
    __typeof__(s.f) *y = &s.f;
    __typeof__(reals[0]) *z = reals;
    printf("%g %g %g %g\n", (*p)(3), (*q)(3), (*r)(3), r[1](3));
    printf("%g %g %g %g\n", (*t)(3), (*u)(3), (*v)(3), (*w)(3));
    printf("%g %g %g\n", (*x)(3), (*y)(3), z[1](3));
    return 0;
}
