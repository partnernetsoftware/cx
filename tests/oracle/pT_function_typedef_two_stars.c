// covers: C99-6.5.2.2 C99-6.7.5.1
/* real ** with a typedef'd function type: result, object, parameter, member, cast and element step. */
#include <stdio.h>

typedef double real(double);
static double twice(double x) { return x * 2; }
static double square(double x) { return x * x; }

static real *table[3] = { square, twice, square };
static real **entry(int k) { return table + k; }
static double both(real **f, double x) { return f[0](x) + 100 * f[1](x); }
struct slot { char c; real **p; real *const q; };

int main(void) {
    real **p = table, *a = square;
    struct slot s = { 1, &a, twice };
    void *raw = &a;
    printf("%g %g %g\n", (*entry(1))(3.0), entry(0)[1](4.0), both(table, 3.0));
    p++;
    printf("%g %d %d\n", (*p)(3.0), p == entry(1), (int)((char *)p - (char *)table));
    *s.p = twice;
    printf("%g %g %g\n", a(5.0), (*s.p)(6.0), s.q(7.0));
    printf("%g %d %d\n", (*(real **)raw)(8.0), (int)sizeof(real **), (int)sizeof s);
    return 0;
}
