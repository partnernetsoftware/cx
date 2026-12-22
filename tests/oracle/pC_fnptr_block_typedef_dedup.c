#include <stdio.h>

/* Regression for x64_fn_type() deduplication: two block-scoped typedefs with
 * the same name 'T' resolving to int vs double must not alias signature slots. */

static double take_i(int x) { return x + 0.25; }
static double take_d(double x) { return x * 2.0; }

int main(void) {
    double r1 = 0.0, r2 = 0.0;
    {
        typedef int T;
        double (*cb)(T) = take_i;
        r1 = cb(3.9);
    }
    {
        typedef double T;
        double (*cb)(T) = take_d;
        r2 = cb(3.5);
    }
    printf("%g %g\n", r1, r2);
    return 0;
}
