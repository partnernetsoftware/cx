/* spec: C99-7.12
 * The value of a double function of <math.h>, also as _Generic selects it. */
#include <math.h>
#include <stdio.h>
#define LOW(x) _Generic((x), float: floorf, default: floor)(x)
#define SIZE(x) _Generic((x), float: fabsf, double: fabs)(x)

static double (*const one[])(double) = {sin, cos, tan, asin, acos, atan, sinh, cosh, tanh, exp, log, log10, floor, ceil, round, trunc, sqrt, cbrt, fabs};
static double (*const two[])(double, double) = {pow, fmod, atan2, hypot, fmax, fmin, copysign};

int main(void) {
    float f = -2.5f;
    double d = -3.5;
    printf("%g %g %g %g\n", (double)LOW(f), LOW(d), (double)SIZE(f), SIZE(d));
    for (int i = 0; i < 19; i++) printf("%.9g ", one[i](0.75));
    for (int i = 0; i < 7; i++) printf("%.9g ", two[i](2.5, -1.5));
    printf("%d %.9g %.9g\n", one[0] == sin, sin(0.75), pow(2.5, -1.5));
    return 0;
}
