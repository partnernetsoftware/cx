#include <math.h>
#include <string.h>

static unsigned long long bits(double x) {
    unsigned long long u;
    memcpy(&u, &x, 8);
    return u;
}

static int close_to(double got, double want, double tol) {
    return fabs(got - want) <= tol;
}

int main(void) {
    double one = 1.0, zero = 0.0;
    double pos_inf = one / zero, neg_inf = -pos_inf;
    double nan = zero / zero;
    if (bits(fmod(-6.0, 3.0)) != 0x8000000000000000ULL) return 1;
    if (fmod(-12.5, 3.0) != -0.5 || fmod(12.5, -3.0) != 0.5) return 2;
    if (fmod(1e-323, 5e-324) != 0.0 || fmod(3.0, pos_inf) != 3.0) return 3;
    double invalid = fmod(pos_inf, 2.0);
    if (invalid == invalid) return 4;
    invalid = fmod(2.0, -zero);
    if (invalid == invalid) return 5;
    if (!close_to(exp(1.0), 2.718281828459045, 5e-16) || exp(-zero) != one) return 6;
    if (exp(pos_inf) != pos_inf || exp(neg_inf) != zero || exp(-745.0) == zero) return 7;
    if (!close_to(log(2.0), 0.6931471805599453, 2e-16) || log(one) != zero) return 8;
    if (!close_to(log(5e-324), -744.4400719213812, 2e-13)) return 9;
    if (log(-zero) != neg_inf || log(pos_inf) != pos_inf) return 10;
    invalid = log(-one);
    if (invalid == invalid) return 11;
    if (!close_to(atan2(1.0, 2.0), 0.4636476090008061, 2e-16)) return 12;
    if (!close_to(atan2(1.0, -2.0), 2.677945044588987, 5e-16)) return 13;
    if (!close_to(atan2(-2.0, 1.0), -1.1071487177940904, 3e-16)) return 14;
    if (bits(atan2(-zero, pos_inf)) != 0x8000000000000000ULL) return 15;
    if (atan2(zero, -zero) != 3.141592653589793 || atan2(-zero, -zero) != -3.141592653589793) return 16;
    if (!close_to(atan2(pos_inf, neg_inf), 2.356194490192345, 5e-16)) return 17;
    invalid = atan2(nan, one);
    if (invalid == invalid) return 18;
    invalid = exp(nan);
    if (invalid == invalid) return 19;
    invalid = log(nan);
    if (invalid == invalid) return 20;
    invalid = fmod(one, nan);
    if (invalid == invalid) return 21;
    return 0;
}
