#include <math.h>
#include <string.h>

static unsigned long long bits(double x) {
    unsigned long long u;
    memcpy(&u, &x, 8);
    return u;
}

int main(void) {
    double zero = 0.0, inf = 1.0 / zero, nan = zero / zero;
    if (pow(zero, zero) != 1.0 || pow(nan, zero) != 1.0 || pow(1.0, nan) != 1.0) return 1;
    if (pow(-2.0, 3.0) != -8.0 || pow(-2.0, -3.0) != -0.125 || pow(-2.0, 4.0) != 16.0) return 2;
    if (pow(-zero, -3.0) != -inf || bits(pow(-inf, -3.0)) != 0x8000000000000000ULL) return 3;
    if (pow(-inf, 0.5) != inf || pow(-1.0, inf) != 1.0 || pow(0.5, -inf) != inf) return 4;
    double bad = pow(-2.0, 0.5);
    if (bad == bad) return 5;
    if (fabs(pow(1.0000000000000002, 4503599627370496.0) - 2.718281828459045) > 5e-16) return 6;
    if (pow(2.0, 1024.0) != inf || pow(2.0, -1075.0) != zero || pow(2.0, -1074.0) != 5e-324) return 7;
    if (ldexp(1.5, 7) != 192.0 || ldexp(-1.5, -2) != -0.375) return 8;
    if (ldexp(1.0, -1075) != zero || ldexp(1.5, -1075) != 5e-324) return 9;
    if (ldexp(5e-324, 1074) != 1.0 || ldexp(5e-324, 2097) != 8.98846567431158e307) return 10;
    if (ldexp(1.0, 2147483647) != inf || bits(ldexp(-1.0, -2147483647 - 1)) != 0x8000000000000000ULL) return 11;
    if (ldexp(-inf, -42) != -inf || bits(ldexp(-zero, 42)) != 0x8000000000000000ULL) return 12;
    bad = ldexp(nan, 42);
    if (bad == bad) return 13;
    if (bits(tan(-zero)) != 0x8000000000000000ULL || fabs(tan(0.7) - 0.8422883804630794) > 3e-16) return 14;
    if (fabs(tan(1.5707963267948966) / 16331239353195370.0 - 1.0) > 5e-16) return 15;
    bad = tan(inf);
    if (bad == bad) return 16;
    if (bits(atan(-zero)) != 0x8000000000000000ULL || atan(-inf) != -1.5707963267948966) return 17;
    if (fabs(atan(-0.5) + 0.4636476090008061) > 2e-16) return 18;
    bad = atan(nan);
    if (bad == bad) return 19;
    return 0;
}
