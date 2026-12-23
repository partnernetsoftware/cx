#include <stdio.h>
#include <math.h>

static void show_modff(const char *tag, float x) {
    float ip = 999.0f;
    float fp = modff(x, &ip);
    if (isnan(x)) {
        printf("modff %s nan=%d %d\n", tag, isnan(ip) != 0, isnan(fp) != 0);
    } else if (isinf(x)) {
        printf("modff %s inf=%d,%d fp=%.1f,%d\n", tag,
               isinf(ip) != 0, signbit(ip) != 0, (double)fp, signbit(fp) != 0);
    } else {
        printf("modff %s ip=%.2f,%d fp=%.2f,%d\n", tag,
               (double)ip, signbit(ip) != 0, (double)fp, signbit(fp) != 0);
    }
}

static void show_scalbnf(const char *tag, float x, int n) {
    float r = scalbnf(x, n);
    if (isnan(r)) {
        printf("scalbnf %s nan=1\n", tag);
    } else if (isinf(r)) {
        printf("scalbnf %s inf=1,%d\n", tag, signbit(r) != 0);
    } else {
        printf("scalbnf %s %.4f,%d\n", tag, (double)r, signbit(r) != 0);
    }
}

int main(void) {
    show_modff("pfrac", 2.75f);
    show_modff("nfrac", -2.75f);
    show_modff("pint", 3.0f);
    show_modff("nint", -3.0f);
    show_modff("pzero", 0.0f);
    show_modff("nzero", -0.0f);
    show_modff("pinf", (float)INFINITY);
    show_modff("ninf", -(float)INFINITY);
    show_modff("nan", (float)NAN);

    show_scalbnf("up", 1.5f, 3);
    show_scalbnf("down", -3.0f, -2);
    show_scalbnf("zero", 0.0f, 100);
    show_scalbnf("nzero", -0.0f, -100);
    show_scalbnf("ovf", 1.0f, 200);
    show_scalbnf("novf", -1.0f, 200);
    show_scalbnf("udf", 1.0f, -200);
    show_scalbnf("nudf", -1.0f, -200);
    show_scalbnf("pinf", (float)INFINITY, -5);
    show_scalbnf("nan", (float)NAN, 5);
    return 0;
}
