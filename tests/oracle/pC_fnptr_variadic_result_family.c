#include <stdarg.h>
#include <stdio.h>

/* Floating results of calls through pointers to variadic functions, crossed with
 * how the pointer is reached and how the result is consumed. */
static double dsum(int n, ...) {
    va_list ap;
    va_start(ap, n);
    double s = 0;
    for (int i = 0; i < n; i++) s += va_arg(ap, double);
    long tail = va_arg(ap, long);
    va_end(ap);
    return s + tail;
}
static float fhalf(int n, ...) { return n + 0.5f; }
static double dneg(int n, ...) { return -n - 0.25; }

typedef double (*VD)(int, ...);
typedef float (*VF)(int, ...);
struct Ops { VD d; VF f; };
static VD gd = dsum;
static VF gf = fhalf;

int main(void) {
    double (*ld)(int, ...) = dsum;
    float (*lf)(int, ...) = fhalf;
    VD arr[2] = { dsum, dneg };
    struct Ops ops = { dneg, fhalf };
    struct Ops *po = &ops;
    static VD sd = dneg;

    double a = ld(3, 1.0, 2.0, 3.5, 4L);
    float b = lf(2);
    double c = gd(1, 0.5, 1L) + gf(1);
    double d = arr[0](2, 1.25, 2.0, 0L) * arr[1](1);
    double e = ops.d(2) - po->f(3);
    double f = (*ld)(0, 7L) / 2;
    double g = sd(4);
    int lt = ld(1, 1.5, 0L) < lf(1);
    long trunc = (long)ld(1, 9.75, 0L);
    double h = 0;
    h += lf(4);
    h -= gd(0, 1L);
    printf("%.2f %.2f %.2f %.4f %.2f %.2f %.2f %d %ld %.2f\n", a, b, c, d, e, f, g, lt, trunc, h);
    printf("%.2f %.2f\n", ld(2, 0.5, 0.25, 0L), (double)lf(0));
    return 0;
}
