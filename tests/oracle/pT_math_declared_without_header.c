// covers: C99-7.12
/* C99 7.1.4p2: a program may declare a library function itself, without its header. */
#include <stdio.h>

double cbrt(double);
double hypot(double, double);
double log10(double);
double atan2(double, double);
double fmax(double, double);

int main(void) {
    static const double x[] = { 8, -0.001, 64, 1e-300, -0.0, 0 };
    for (int i = 0; i < (int)(sizeof x / sizeof *x); i++) printf("cbrt %.17g\n", cbrt(x[i]));
    printf("hypot %.17g %.17g %.17g %.17g\n", hypot(3, 4), hypot(1e200, -1e200), hypot(1e-310, 1e-310), hypot(0.1, 0.7));
    printf("%.17g %.17g %.17g\n", log10(1000), atan2(1, 2), fmax(1, 2));
    return 0;
}
