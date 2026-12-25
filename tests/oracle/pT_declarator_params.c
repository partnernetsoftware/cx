#include <stdarg.h>
#include <stdio.h>
static int two(int a, int b) { return a * 10 + b; }
static double half(double a, float b) { return a / 2 + b; }
static int sum(int n, ...) { va_list ap; int s = 0; va_start(ap, n); while (n--) s = s * 10 + va_arg(ap, int); va_end(ap); return s; }
typedef double (*half_ptr)(double, float);
typedef int (*two_ptr)(int, int);
typedef int (*sum_ptr)(int, ...);
struct ops { int n; half_ptr one; sum_ptr v; double (*h[2])(double, float); };
static half_ptr g1[sizeof(two_ptr) / 4], g2 = half;
static sum_ptr v1 = 0, v2 = sum;
int main(void) {
    struct ops o = {1, half, sum, {half, half}};
    half_ptr a = (half_ptr)(two_ptr)half, b = half;
    sum_ptr c = (sum_ptr)(two_ptr)sum, d = sum;
    half_ptr e = (int)sizeof(int) == 4 ? half : 0, f = half;
    half_ptr aa[2] = {(half_ptr)(two_ptr)half, half}, ab = half;
    static half_ptr s1 = 0, s2 = half;
    half_ptr z;
    two_ptr y;
    printf("%g %g\n", a(3, 1), b(3, 1));
    printf("%d %d\n", c(2, 3, 4), d(2, 3, 4));
    printf("%g %g\n", e(3, 1), f(3, 1));
    printf("%g %g %g\n", aa[0](3, 1), aa[1](3, 1), ab(3, 1));
    printf("%g %g %d\n", s2(3, 1), g2(3, 1), v2(2, 5, 6));
    printf("%g\n", (*o.one)(o.v(1, 4), o.n));
    printf("%g\n", (z = o.one)(3, 1));
    printf("%d %g\n", ((void)o.one(1, 1), y = two)(3, 1), (o.v(1, 1), o.one)(3, 1));
    printf("%g\n", (*(o.n ? o.one : z))(3, 1));
    printf("%d\n", (*(o.one ? o.v : 0))(3, 1, 2, 3));
    printf("%g\n", ((half_ptr)(void *)o.one)(3, 1));
    printf("%d %d\n", ((sum_ptr)(void *)o.v)(2, 3, 1), (*(sum_ptr)(two_ptr)o.v)(2, 3, 1));
    printf("%d\n", (o.v)(o.v(1, 2), (int)o.one(3, 1), 7));
    for (half_ptr p = (half_ptr)(two_ptr)half, q = half; o.n; o.n--) printf("%g %g\n", p(3, 1), q(3, 1));
    (void)z; (void)s1; (void)g1; (void)v1;
    return 0;
}
