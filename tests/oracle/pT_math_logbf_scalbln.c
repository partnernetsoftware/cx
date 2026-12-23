#include <stdio.h>
#include <math.h>

static void show_logbf(const char *tag, float x) {
    float lb = logbf(x);
    int ilb = ilogbf(x);
    if (isnan(lb)) {
        printf("logbf %s nan=1 ilogbf=%d\n", tag, ilb == FP_ILOGBNAN);
    } else if (isinf(lb)) {
        if (x == 0.0f) printf("logbf %s inf=1,%d ilogbf0=%d\n", tag, signbit(lb) != 0, ilb == FP_ILOGB0);
        else printf("logbf %s inf=1,%d ilogbf=%d\n", tag, signbit(lb) != 0, ilb);
    } else {
        printf("logbf %s %.1f ilogbf=%d\n", tag, (double)lb, ilb);
    }
}

static void show_scalbln(const char *tag, double x, long n) {
    double r = scalbln(x, n);
    if (isnan(r)) printf("scalbln %s nan=1\n", tag);
    else if (isinf(r)) printf("scalbln %s inf=1,%d\n", tag, signbit(r) != 0);
    else printf("scalbln %s %.4f,%d\n", tag, r, signbit(r) != 0);
}

static void show_scalblnf(const char *tag, float x, long n) {
    float r = scalblnf(x, n);
    if (isnan(r)) printf("scalblnf %s nan=1\n", tag);
    else if (isinf(r)) printf("scalblnf %s inf=1,%d\n", tag, signbit(r) != 0);
    else printf("scalblnf %s %.4f,%d\n", tag, (double)r, signbit(r) != 0);
}

int main(void) {
    show_logbf("one", 1.0f);
    show_logbf("pos", 6.0f);
    show_logbf("neg", -0.25f);
    show_logbf("sub", 0x1p-140f);
    show_logbf("pzero", 0.0f);
    show_logbf("nzero", -0.0f);
    show_logbf("pinf", (float)INFINITY);
    show_logbf("ninf", -(float)INFINITY);
    show_logbf("nan", (float)NAN);

    show_scalbln("up", 1.5, 3L);
    show_scalbln("down", -3.0, -2L);
    show_scalbln("huge_pos", 1.0, 1000000000000L);
    show_scalbln("huge_neg", -1.0, -1000000000000L);
    show_scalbln("nzero", -0.0, 1000000000000L);
    show_scalbln("pinf", INFINITY, -1000000000000L);
    show_scalbln("nan", NAN, 5L);

    show_scalblnf("up", 1.5f, 3L);
    show_scalblnf("down", -3.0f, -2L);
    show_scalblnf("huge_pos", 1.0f, 1000000000000L);
    show_scalblnf("huge_neg", -1.0f, -1000000000000L);
    show_scalblnf("nzero", -0.0f, 1000000000000L);
    show_scalblnf("pinf", (float)INFINITY, -1000000000000L);
    show_scalblnf("nan", (float)NAN, 5L);
    return 0;
}
