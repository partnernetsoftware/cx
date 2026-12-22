#include <stdio.h>

typedef double (*dcb_t)(double);
struct P { double a, b; };
struct Q { long a, b, c; };

static double cb_d(double y) { return y; }
static float cb_f(float y) { return y; }
static int cb_i(double y) { return (int)y; }
static double cb_noarg(void) { return 3.5; }
static int cb_fd(float x, double y) { return (int)(x * y); }
static struct P cb_rec(double x) { struct P p; p.a = x; p.b = x + 1.0; return p; }
static struct Q cb_bigrec(long x) { struct Q q; q.a = x; q.b = x + 1; q.c = 5; return q; }
static double cb_mid(double (*f)(double)) { return f(14.0); }
static int g_vals[3] = { 1, 2, 14 };
static int *cb_ptr(int i) { return g_vals + i; }

static int g_direct(double (*c)(double)) { return (int)(c(3.5) * 4.0); }
static int g_float(float (*c)(float)) { return (int)(c(3.5f) * 4.0f); }
static int g_intret(int (*c)(double)) { return c(14.0); }
static int g_second(double z, double (*c)(double)) { return (int)(c(z) * 4.0); }
static int g_star(double (*c)(double)) { return (int)((*c)(3.5) * 4.0); }
static int g_noarg(double (*c)(void)) { return (int)(c() * 4.0); }
static double g_retdbl(double (*c)(double)) { return c(3.5) * 4.0; }
static int g_typedef(dcb_t c) { return (int)(c(3.5) * 4.0); }
static int g_fnparam(double c(double)) { return (int)(c(3.5) * 4.0); }
static int g_assign(double (*c)(double)) { double v = c(3.5); return (int)(v * 4.0); }
static int g_add(double (*c)(double)) { return (int)(c(3.5) + c(3.5) + c(3.5) + c(3.5)); }
static int g_conv(int (*f)(double)) { return f(14); }
static int g_fltarg(int (*f)(float, double)) { return f(3.5f, 4); }
static int g_rec(struct P (*f)(double)) { struct P p = f(6.5); return (int)(p.a + p.b); }
static long g_bigrec(struct Q (*f)(long)) { struct Q q = f(4); return q.a + q.b + q.c; }
static int g_nest(double (*k)(double (*)(double)), double (*f)(double)) { return (int)k(f); }
static int g_twocb(double (*f)(double), double (*h)(double)) { return (int)(f(6.0) + h(8.0)); }
static int g_ptr(int *(*f)(int)) { return *f(2); }

struct V {
    int (*f)(double (*c)(double));
};

int main(void) {
    struct V v = { g_direct };
    int (*lp)(double (*c)(double)) = g_direct;
    printf("%d %d %d %d %d %d %.0f %d %d %d %d %d %d | %d %d %d %ld %d %d %d\n",
           g_direct(cb_d), g_float(cb_f), g_intret(cb_i), g_second(3.5, cb_d),
           g_star(cb_d), g_noarg(cb_noarg), g_retdbl(cb_d), g_typedef(cb_d),
           g_fnparam(cb_d), g_assign(cb_d), g_add(cb_d), v.f(cb_d), lp(cb_d),
           g_conv(cb_i), g_fltarg(cb_fd), g_rec(cb_rec), g_bigrec(cb_bigrec),
           g_nest(cb_mid, cb_d), g_twocb(cb_d, cb_d), g_ptr(cb_ptr));
    return 0;
}
