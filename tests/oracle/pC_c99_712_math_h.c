// covers: C99-7.12
#include <math.h>
#include <stdio.h>

static volatile double input = 0.375;

int main(void) {
    double x = input;
    double nz = -0.0;
    double inf = INFINITY;
    double nan = NAN;
    double tiny = 4.9406564584124654e-324;
    double large = 1.7976931348623157e308;
    int exponent = 17;

    /* Compare transcendental results at 13 significant decimal digits. */
    printf("trig %.12e %.12e %.12e %.12e\n", sin(x), cos(x), tan(x), sin(1e100));
    printf("inverse %.12e %.12e %.12e %.12e\n", asin(x), acos(x), atan(x), atan2(x, -1.25));
    printf("exp-log %.12e %.12e %.12e %.12e\n", exp(x), log(x), log10(x), pow(x, -2.25));
    printf("basic %.12e %.12e %.12e %.12e\n", sqrt(x), fabs(-x), hypot(x, -1.25), cbrt(-x));
    printf("round %.1f %.1f %.1f %.1f %.1f\n", floor(-2.75), ceil(-2.75),
           trunc(-2.75), round(-2.5), round(2.5));
    printf("mod %.2f %.2f %.12e %.1f\n", fmod(-7.25, 2.0), fmod(7.25, -2.0),
           fmod(large, 3.0), fmod(x, inf));
    printf("min-max %.3f %.3f %.3f %.3f %.3f\n", fmin(x, -x), fmax(x, -x),
           fmin(nan, x), fmax(x, nan), copysign(x, -1.0));

    double fraction = frexp(-3.5, &exponent);
    printf("frexp %.3f %d %.3f\n", fraction, exponent, ldexp(fraction, exponent));
    fraction = frexp(tiny, &exponent);
    printf("subnormal %.1f %d %d %d %d %.12e %.12e\n", fraction, exponent,
           ldexp(fraction, exponent) == tiny, ldexp(tiny, -1) == 0.0,
           fmod(7.0 * tiny, 3.0 * tiny) == tiny, cbrt(tiny), log10(tiny));
    fraction = frexp(nz, &exponent);
    printf("signed zeros %d %d %d %d %d %d %d %d\n", !!signbit(fraction), exponent,
           !!signbit(trunc(-x)), !!signbit(fmod(-4.0, 2.0)), !!signbit(ldexp(nz, 2000)),
           !!signbit(copysign(0.0, nz)), !!signbit(atan2(nz, 1.0)), !!signbit(cbrt(nz)));
    printf("scale %.12e %.12e %d %d\n", hypot(3e200, 4e200), hypot(3e-200, 4e-200),
           !!isinf(ldexp(-large, 1)), !!signbit(ldexp(-large, 1)));
    fraction = frexp(large, &exponent);
    printf("limits %d %d %d %d\n", exponent, ldexp(fraction, exponent) == large,
           trunc(large) == large, trunc(-inf) == -inf);
    printf("quadrants %.12e %.12e %.12e %.12e\n", atan2(0.0, nz), atan2(nz, nz),
           atan2(inf, -inf), atan2(-inf, inf));
    printf("classify %d %d %d %d %d %d %d %d\n", !!isnan(nan), !!isinf(-inf),
           !!isfinite(x), !!isfinite(inf), !!isfinite(nan), !!signbit(-inf),
           !!signbit(fabs(nz)), !!isinf(hypot(inf, nan)));
    printf("domain %d %d %d %d %d %d %d %d %d\n", !!isnan(sqrt(-x)), !!isnan(asin(2.0)),
           !!isnan(acos(2.0)), !!isnan(sin(inf)), !!isnan(fmod(x, 0.0)),
           !!isnan(pow(-x, 0.5)), log(0.0) == -inf, !!isinf(exp(1000.0)),
           !!isnan(fmin(nan, nan)));
    return 0;
}
