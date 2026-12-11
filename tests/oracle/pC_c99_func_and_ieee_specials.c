// covers: C99-6.4.2.2, C99-7.12
#include <stdio.h>
#include <string.h>
#include <math.h>

static int helper_fn(void) {
    printf("%s %zu %c\n", __func__, sizeof(__func__), __func__[0]);
    return strcmp(__func__, "helper_fn") == 0;
}

int main(void) {
    int ok = helper_fn();
    printf("%s %zu %d\n", __func__, sizeof(__func__), ok);

    double pinf = INFINITY;
    double ninf = -INFINITY;
    double nanv = NAN;
    double zero = 0.0;
    double nzero = -0.0;
    double fin = 3.25;

    printf("%d %d %d %d\n", isnan(nanv) != 0, isnan(fin) != 0, isnan(pinf) != 0, nanv != nanv);
    printf("%d %d %d %d\n", isinf(pinf) != 0, isinf(ninf) != 0, isinf(fin) != 0, isinf(nanv) != 0);
    printf("%d %d %d %d\n", isfinite(fin) != 0, isfinite(zero) != 0, isfinite(pinf) != 0, isfinite(nanv) != 0);
    printf("%d %d %d %d\n", signbit(nzero) != 0, signbit(zero) != 0, signbit(ninf) != 0, signbit(pinf) != 0);
    return 0;
}
