// covers: C99-7.12
/* C99 F.9 special values, the ends of the ranges and results that are subnormal or exact.
 * The host computes each of these correctly rounded, so its bits are the expected ones. */
#include <math.h>
#include <stdio.h>
#include <string.h>

static void show(double r) {
    unsigned long long bits;
    memcpy(&bits, &r, 8);
    if (r != r) printf(" nan");
    else printf(" %llx", bits);
}

int main(void) {
    const double v[] = {0.0, -0.0, 1.0, -1.0, 0.5, -0.5, 2.5, -3.0, INFINITY, -INFINITY, NAN, 0x1p-1074, -0x1p-1074, 0x1p-1022,
        0x1.8p+1023, -0x1.fffffffffffffp+1023, 1e-300, 1e19, -1e300, 0x1p-28, 0x1p-27, 48.0,
        709.782712893384, 710.475860073944, -708.3964185322641, -744.4400719213812, -745.1332191019412, -746.5};
    int n = sizeof v / sizeof v[0];
    for (int i = 0; i < n; i++) {
        double x = v[i];
        printf("%d", i);
        show(sin(x)); show(cos(x)); show(tan(x)); show(asin(x)); show(acos(x)); show(atan(x));
        show(sinh(x)); show(cosh(x)); show(tanh(x)); show(exp(x)); show(log(x)); show(log10(x));
        for (int j = 0; j < 14; j++) { show(pow(x, v[j])); show(atan2(x, v[j])); show(atan2(v[j], x)); }
        printf("\n");
    }
    for (int i = -33; i < 34; i++) { show(pow(3.0, i)); show(pow(1.5, i)); show(pow(-7.0, i)); }
    for (int i = -1080; i < 1025; i += 7) show(pow(2.0, i));
    for (int i = 0; i < 23; i++) { show(pow(10.0, i)); show(log10(pow(10.0, i))); }
    show(pow(2097153.0, 3.0)); show(pow(94906267.0, 2.0));
    printf("\n");
    return 0;
}
