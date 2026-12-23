#include <stdio.h>
#include <math.h>

static void show_modf(const char *tag, double x) {
    double ip = 999.0;
    double fp = modf(x, &ip);
    if (isnan(x)) {
        printf("modf %s nan=%d %d\n", tag, isnan(ip) != 0, isnan(fp) != 0);
    } else if (isinf(x)) {
        printf("modf %s inf=%d,%d fp=%.1f,%d\n", tag,
               isinf(ip) != 0, signbit(ip) != 0, fp, signbit(fp) != 0);
    } else {
        printf("modf %s ip=%.2f,%d fp=%.2f,%d\n", tag,
               ip, signbit(ip) != 0, fp, signbit(fp) != 0);
    }
}

static void show_scalbn(const char *tag, double x, int n) {
    double r = scalbn(x, n);
    if (isnan(r)) {
        printf("scalbn %s nan=1\n", tag);
    } else if (isinf(r)) {
        printf("scalbn %s inf=1,%d\n", tag, signbit(r) != 0);
    } else {
        printf("scalbn %s %.4f,%d\n", tag, r, signbit(r) != 0);
    }
}

int main(void) {
    show_modf("pfrac", 2.75);
    show_modf("nfrac", -2.75);
    show_modf("pint", 3.0);
    show_modf("nint", -3.0);
    show_modf("pzero", 0.0);
    show_modf("nzero", -0.0);
    show_modf("pinf", INFINITY);
    show_modf("ninf", -INFINITY);
    show_modf("nan", NAN);

    show_scalbn("up", 1.5, 3);
    show_scalbn("down", -3.0, -2);
    show_scalbn("zero", 0.0, 100);
    show_scalbn("nzero", -0.0, -100);
    show_scalbn("ovf", 1.0, 2000);
    show_scalbn("novf", -1.0, 2000);
    show_scalbn("udf", 1.0, -2000);
    show_scalbn("nudf", -1.0, -2000);
    show_scalbn("pinf", INFINITY, -5);
    show_scalbn("nan", NAN, 5);
    return 0;
}
