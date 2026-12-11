#include <math.h>
#include <string.h>

static unsigned long long bits(double x) {
    unsigned long long u;
    memcpy(&u, &x, 8);
    return u;
}

int main(void) {
    double zero = 0.0, inf = 1.0 / zero, nan = zero / zero;
    double half_pi = 1.5707963267948966;
    if (asin(1.0) != half_pi || asin(-1.0) != -half_pi) return 1;
    if (bits(asin(-zero)) != 0x8000000000000000ULL || asin(5e-324) != 5e-324) return 2;
    if (acos(1.0) != zero || acos(-1.0) != 3.141592653589793 || acos(-zero) != half_pi) return 3;
    if (fabs(asin(0.5) - 0.5235987755982989) > 2e-16) return 4;
    if (fabs(acos(0.9999999999999999) - 1.4901161193847656e-8) > 4e-24) return 5;
    double v = asin(1.0000000000000002);
    if (v == v) return 6;
    v = acos(-inf);
    if (v == v) return 7;
    v = asin(nan);
    if (v == v) return 8;
    v = acos(nan);
    if (v == v) return 9;
    int exponents[3];
    exponents[0] = 12345;
    exponents[1] = 12345;
    exponents[2] = 12345;
    v = frexp(-6.0, &exponents[1]);
    if (v != -0.75 || exponents[1] != 3 || exponents[0] != 12345 || exponents[2] != 12345) return 10;
    v = frexp(5e-324, &exponents[1]);
    if (v != 0.5 || exponents[1] != -1073) return 11;
    v = frexp(1.7976931348623157e308, &exponents[1]);
    if (v != 0.9999999999999999 || exponents[1] != 1024) return 12;
    v = frexp(-zero, &exponents[1]);
    if (bits(v) != 0x8000000000000000ULL || exponents[1] != 0) return 13;
    if (frexp(-inf, &exponents[1]) != -inf) return 14;
    v = frexp(nan, &exponents[1]);
    if (v == v) return 15;
    if (round(0.5) != 1.0 || round(-0.5) != -1.0 || round(2.5) != 3.0 || round(-2.5) != -3.0) return 16;
    if (bits(round(-0.49999999999999994)) != 0x8000000000000000ULL) return 17;
    if (round(0.49999999999999994) != zero || round(-inf) != -inf || round(4503599627370495.5) != 4503599627370496.0) return 18;
    v = round(nan);
    if (v == v) return 19;
    return 0;
}
