/* sscanf floating conversions (%a %e %f %g, upper case, with l and without): hex
 * significands, inf, infinity, nan, signs, widths that cut a number, matching
 * failures on a partial subject, assignment suppression and the next directive reading on.
 * Values print as bit patterns. Not here, because glibc departs from C99 7.19.6.2p9 and p12
 * on them: nan(n-chars) (glibc stops after "nan") and the partial subjects "1e+", "0x1p",
 * "nan(" (glibc converts a shorter prefix instead of failing the match);
 * std/libc/tests/check-sscanf-float.cx in cx-pkgs pins those. Apple's libc reads the
 * partial subjects "0x" as 0 and "infin" as inf (r=1) where C99 7.19.6.2p9 makes them a
 * matching failure, so those inputs are left out on macOS; Linux and the cx-pkgs check pin
 * them. */
#include <stdio.h>
#include <string.h>

static const char *inputs[] = {
    "0x1p-3 7", "0X1.8P+1 7", "-0x10 7", "  +.25x 7", "1.5e-3 7", "inf 7", "-INFINITY 7",
    "NaN 7", "1e400 7",
#ifndef __APPLE__
    "0x 7", "infin 7",
#endif
    "0x1.fffffep127 7", "1e-46 7", "-0 7", 0
};

static unsigned long long bits(double d) {
    unsigned long long b;
    memcpy(&b, &d, sizeof b);
    return b;
}

int main(void) {
    static const char *dfmts[] = {"%lf %d", "%la %d", "%le %d", "%lg %d", "%lA %d", "%lE %d", "%lG %d", "%lF %d"};
    static const char *ffmts[] = {"%f %d", "%a %d", "%e %d", "%g %d"};
    for (int i = 0; inputs[i]; i++) {
        for (int j = 0; j < 8; j++) {
            double d = -7;
            int k = -1;
            int r = sscanf(inputs[i], dfmts[j], &d, &k);
            unsigned long long b;
            memcpy(&b, &d, sizeof b);
            if (d != d) b &= 0xfff0000000000000ULL;
            printf("[%s] %s r=%d d=%016llx k=%d\n", inputs[i], dfmts[j], r, b, k);
        }
        for (int j = 0; j < 4; j++) {
            float f = -7;
            int k = -1;
            int r = sscanf(inputs[i], ffmts[j], &f, &k);
            unsigned int b;
            memcpy(&b, &f, sizeof b);
            if (f != f) b &= 0xffc00000U;
            printf("[%s] %s r=%d f=%08x k=%d\n", inputs[i], ffmts[j], r, b, k);
        }
    }
    double d = -7, e = -7;
    int k = -1;
    int r = sscanf("0x1p4 2.5 9", "%*la %3lf %d", &d, &k);
    printf("suppress r=%d d=%016llx k=%d\n", r, bits(d), k);
    r = sscanf("12345.5", "%4lf%lf", &d, &e);
    printf("width r=%d d=%016llx e=%016llx\n", r, bits(d), bits(e));
    return 0;
}
