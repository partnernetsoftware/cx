#include <stdio.h>
#include <math.h>

static void show_frexpf(const char *tag, float x) {
    int e = 999;
    float m = frexpf(x, &e);
    if (isnan(x)) {
        printf("frexpf %s nan=%d\n", tag, isnan(m) != 0);
    } else if (isinf(x)) {
        printf("frexpf %s inf=%d,%d\n", tag, isinf(m) != 0, signbit(m) != 0);
    } else {
        printf("frexpf %s m=%.4f,%d e=%d\n", tag, (double)m, signbit(m) != 0, e);
    }
}

static void show_logb(const char *tag, double x) {
    double lb = logb(x);
    int ilb = ilogb(x);
    if (isnan(lb)) {
        printf("logb %s nan=1 ilogb=%d\n", tag, ilb == FP_ILOGBNAN);
    } else if (isinf(lb)) {
        if (x == 0.0) printf("logb %s inf=1,%d ilogb0=%d\n", tag, signbit(lb) != 0, ilb == FP_ILOGB0);
        else printf("logb %s inf=1,%d ilogb=%d\n", tag, signbit(lb) != 0, ilb);
    } else {
        printf("logb %s %.1f ilogb=%d\n", tag, lb, ilb);
    }
}

int main(void) {
    show_frexpf("pos", 6.0f);
    show_frexpf("neg", -0.375f);
    show_frexpf("sub", 0x1p-140f);
    show_frexpf("pzero", 0.0f);
    show_frexpf("nzero", -0.0f);
    show_frexpf("pinf", (float)INFINITY);
    show_frexpf("ninf", -(float)INFINITY);
    show_frexpf("nan", (float)NAN);

    show_logb("one", 1.0);
    show_logb("pos", 6.0);
    show_logb("neg", -0.25);
    show_logb("sub", 0x1p-1050);
    show_logb("pzero", 0.0);
    show_logb("nzero", -0.0);
    show_logb("pinf", INFINITY);
    show_logb("ninf", -INFINITY);
    show_logb("nan", NAN);
    return 0;
}
