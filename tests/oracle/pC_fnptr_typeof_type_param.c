#include <stdio.h>
#ifdef __clang__
#pragma clang diagnostic ignored "-Wconstant-conversion"
#pragma clang diagnostic ignored "-Wliteral-conversion"
#endif

/* A parameter of a function pointer written as __typeof__ of a type is of that type, not a function. */
typedef double real;
typedef struct { float (*mix)(__typeof__(float), __typeof__(_Bool), int); } table;

static double scale(double x, int k) { return x * 10 + k; }
static double last(double *v, double k) { return v[1] - k; }
static float mix(float x, _Bool on, int k) { return x * 3 + on * 100 + k; }
static int low(unsigned char c, long n) { return c * 10 + (int)n; }
static double second(const double *v, real k) { return v[1] * k; }

int main(void) {
    double (*p)(__typeof__(double), int) = scale;
    double (*q)(const __typeof__ (real) x, __typeof__(int) k) = scale;
    double (*r[2])(volatile __typeof__(const double), int) = { scale, scale };
    table t = { mix };
    int (*c)(__typeof__(unsigned char), __typeof__(long)) = low;
    double (*v)(__typeof__(const double) *, __typeof__(real)) = second;
    double (*w)(__typeof__(double[2]), double) = last;
    double two[2] = { 3, 4 };
    int k = 7;
    printf("%g %g %g\n", p(k, 1), q(k, 1), r[1](k, 1));
    printf("%g %g\n", (double)t.mix(k, 256, 2.9), (double)t.mix(k, 0.5, k));
    printf("%d %d\n", c(300, 5), c(-1, k));
    printf("%g %g\n", v(two, k), w(two, k));
    return 0;
}
