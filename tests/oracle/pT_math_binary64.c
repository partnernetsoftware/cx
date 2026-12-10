#include <math.h>
#include <stdio.h>
#include <string.h>

static unsigned long bits(double x) {
    unsigned long u;
    memcpy(&u, &x, sizeof u);
    return u;
}

static double value(unsigned long u) {
    double x;
    memcpy(&x, &u, sizeof x);
    return x;
}

int main(void) {
    double tiny = value(1);
    double near_one = value(0x3fefffffffffffffUL);
    double inf = exp(1000.0);
    double bad = sqrt(-1.0);
    printf("%d %d %d %d %d\n", inf > value(0x7fefffffffffffffUL), bad != bad,
           log(0.0) == -inf, acos(2.0) != acos(2.0), pow(-2.0, 0.5) != pow(-2.0, 0.5));
    printf("%.14e %.14e %.14e %.14e\n", sqrt(tiny), log(tiny), acos(near_one), asin(-near_one));
    printf("%.14e %.14e %.14e\n", exp(-744.0), pow(value(0x3ff0000000000001UL), 4503599627370496.0),
           tan(value(0x3ff921fb54442d18UL)));
    printf("%.14e %.14e %.14e\n", sinh(tiny), cosh(710.0), tanh(-30.0));
    printf("%016lx %016lx %016lx %016lx %016lx %016lx\n",
           bits(fabs(-0.0)), bits(atan(-0.0)), bits(tanh(-0.0)),
           bits(ceil(-0.2)), bits(round(-0.5)), bits(pow(-0.0, 3.0)));
    printf("%.0f %.0f %.0f %.0f\n", floor(-12.34), ceil(12.34), round(12.5), pow(-2.0, 3.0));
    return 0;
}
