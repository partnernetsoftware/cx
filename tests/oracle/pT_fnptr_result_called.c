/* A function pointer that a function pointer returned is called in turn, with its own parameters. */
#include <stdarg.h>
#include <stdio.h>

typedef double (*real)(double);
typedef int (*small)(signed char, _Bool);
typedef int (*sum)(int, ...);
typedef int (*num)(int);
typedef float (*single)(float);

static double half(double x) { return x / 2; }
static double twice(double x) { return x * 2; }
static int narrow(signed char c, _Bool b) { return c * 10 + b; }
static int add(int n, ...) {
    va_list ap;
    int s = 0;
    va_start(ap, n);
    while (n--) s += (int)va_arg(ap, double);
    va_end(ap);
    return s;
}
static int inc(int x) { return x + 1; }
static int neg(int x) { return -x; }
static float third(float x) { return x / 4; }

static real reals[2] = {half, twice};
static num nums[2] = {inc, neg};
static real pick_real(int k) { return reals[k]; }
static real *row_real(double k) { return reals + (int)k; }
static small pick_small(int k) { return k ? narrow : 0; }
static sum pick_sum(void) { return add; }
static num pick_num(double k) { return nums[(int)k]; }
static num *row_num(int k) { return nums + k; }
static single pick_single(int k) { (void)k; return third; }
static real by_result(num f) { return reals[f(0)]; }

typedef real get_real(int);
typedef num get_num(double);
typedef real (*step)(int);
static step pick_step(double k) { return k > 0.5 ? pick_real : 0; }

struct table {
    real (*a)(int), *(*b)(double);
    num (*c)(double), *(*d)(int), e;
    single (*f)(int);
    real (*g)(num), (*h)(int); /* the parameter of g is a function pointer too, with other parameters */
};
static real (*g_real)(int) = pick_real, *(*g_row)(double) = row_real;
static num (*g_num)(double) = pick_num, *(*g_nums)(int) = row_num, g_plain = inc;
static real (**g_real_at)(int) = &g_real;
static num (**g_num_at)(double) = &g_num;
static step (*g_step)(double) = pick_step;

static double through(get_real *f, get_num *h, int k) { return (*f)(k)(3) + h(k)(2.9); }

int main(void) {
    static real (*s_real)(int) = pick_real;
    real (*l_real)(int) = pick_real, *(*l_row)(double) = row_real;
    small (*l_small)(int) = pick_small;
    sum (*l_sum)(void) = pick_sum;
    get_real *t_real = pick_real;
    get_num *t_num = pick_num;
    struct table t = {pick_real, row_real, pick_num, row_num, neg, pick_single, by_result, pick_real}, *p = &t;
    __typeof__(pick_real) *y = pick_real;
    __typeof__(half) *(*z)(int) = pick_real;
    __typeof__(reals[0]) (*w)(int) = pick_real;
    void (*raw)(void) = (void (*)(void))pick_real;
    num (*mixed[2])(double) = {pick_num, pick_num}, (**at)(double) = mixed;

    printf("%g %g %g\n", g_real(0)(3), (*g_real)(1)(3), (*g_real_at)(0)(5));
    printf("%g %g %g\n", g_row(0)[1](3), (*g_row(1))(3), (*(*g_row)(0))(3));
    printf("%d %d %d\n", g_num(0)(2.9), (*g_num_at)(1)(2.9), (*g_nums(1))(7));
    printf("%g %g %g %g\n", s_real(1)(7), l_real(0)(7), l_row(0.5)[0](7), (*l_row(1))(7));
    printf("%d %d\n", l_small(1)(258 + 1, 2), (*(*l_small)(1))(-3, 0));
    printf("%d %d\n", l_sum()(2, 1.5, 2.5), (*l_sum)()(1, 4.0f));
    printf("%g %d %g\n", t_real(1)(9), t_num(1)(9), (*t_real)(0)(9));
    printf("%g %g %d %d %d %g\n", t.a(0)(3), t.b(0)[1](3), t.c(0)(3.9), (*t.d(1))(3), t.e(3), t.f(0)(3));
    printf("%g %g %d %d %g\n", p->a(1)(3), (*p->b(0))(3), p->c(1)(3.9), p->d(0)[1](3), (*p->f)(0)(3));
    printf("%g %g %g\n", t.g(inc)(3), t.h(0)(3), p->h(1)(3));
    printf("%g %g %g\n", y(1)(3), z(0)(3), w(1)(3));
    printf("%g %g\n", ((real (*)(int))raw)(0)(3), (*(real (*)(int))raw)(1)(3));
    printf("%d %d\n", (*at)(0)(5.5), at[1](1)(5.5));
    printf("%g %g\n", g_step(1)(0)(3), (*(*g_step)(1))(1)(3));
    printf("%g %g\n", through(pick_real, pick_num, 0), through(*pick_real, pick_num, 1));
    real (*x[2])[2] = {&reals, 0}; /* pointers to rows */
    x[1] = x[0];
    printf("%g %g %d %d\n", (*x[1])[1](3), (**x[0])(3), (int)((char *)(&x + 1) - (char *)&x), (int)((char *)(x[0] + 1) - (char *)x[0]));
    printf("%g %g\n", (l_real(0) ? l_real(1) : half)(3), (g_plain(0), g_real(0))(3));
    return 0;
}
