/* strtod/strtof/atof: hex significands, INF/NAN spellings, exact endptr and
 * ERANGE, printed as bit patterns. */
/* Windows: the UCRT strtod reference is wrong on hex inputs that round up to the least normal
 * (0x0.fffffffffffff8p-1022 -> 2^-1020, 0x1.fffffffffffff8p-1023 -> 2^-1019,
 * 0x1.fffffffffffffp-1023 -> 0); they are skipped there and pT_strtod_hex_subnormal.c
 * checks cx against the Linux bits. macOS: libc accepts a space inside nan(...), which is not
 * an n-char-sequence (C99 7.20.1.3p3); skipped there. */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *inputs[] = {
    "0x1p-3", "0X1P+3", "-0x1.8", "+0xA.8p1", "  0x10", "0x.8p1", "0x1.p1",
    "0x1.fffffffffffff8p0", "0x1.fffffffffffff7p0", "0x1.fffffffffffff80001p0",
    "0x1.ffffffffffffe8p0", "0x1.0000000000000800p0", "0x1.0000000000001800p0",
    "0x1p-1074", "0x1p-1075", "0x1.0000001p-1075", "0x1.8p-1074", "0x1p-1022",
    "0x0.fffffffffffff8p-1022", "0x1p1023", "0x1.fffffffffffffp1023", "0x1p1024",
    "0x1.fffffffffffff8p1023", "-0x1p99999", "0x1p-99999", "0x0p0", "-0x0",
    "0x", "0X", "0xg", "-0x", "0x.p1", "0x1p", "0x1p+", "0x1pz", "0x1P-",
    "0x00000000000000000000000001p-80", "0x123456789abcdef0123p0",
    "inf", "INF", "-Inf", "infinity", "-INFINITY", "infin", "infinit", "+iNfInItY",
    "nan", "NaN", "-nan", "nan()", "nan(12)", "nan(abc_9)", "nan(", "nan(a b)",
    "nan(12", "na", "in", "1e400", "-1e400", "1e-400", "2.4703282292062328e-324",
    "2.4703282292062327e-324", "4e-320", "1.7976931348623157e308",
    "1.7976931348623159e308", "1e", "1e+", ".e1", ".", "-", "", "  +.5x",
    "-+7", "+-7", "--7", "++7", "- 7", "+ 7", "-\t.5", " -+0x1p3", "-+inf",
    "0x1p-149", "0x1p-150", "0x1.000002p-150", "0x1.fffffep127", "0x1.ffffffp127",
    "3.4028235677973366e38", "1e-46", "1e39", "0x1.fffffffffffff8p-1023", "0x1.fffffffffffffp-1023",
    "0x1.ffffffp-127", "0x1.fffffep-127", "2.2250738585072013e-308", "2.2250738585072012e-308",
    "1.17549433e-38", "1.1754942e-38", "1.00000017881393432617187499", "7.038531e-26", 0
};

int main(void) {
    for (int i = 0; inputs[i]; i++) {
        const char *s = inputs[i];
#if defined(_WIN32)
        if (!strcmp(s, "0x0.fffffffffffff8p-1022") || !strcmp(s, "0x1.fffffffffffff8p-1023") ||
            !strcmp(s, "0x1.fffffffffffffp-1023")) {
            printf("[%s] skipped: UCRT reference\n", s);
            continue;
        }
#endif
#if defined(__APPLE__)
        if (!strcmp(s, "nan(a b)")) {
            printf("[%s] skipped: Apple libc reference\n", s);
            continue;
        }
#endif
        char *end;
        unsigned long long b;
        unsigned int fb;
        errno = 0;
        double d = strtod(s, &end);
        int de = errno, dn = (int)(end - s);
        memcpy(&b, &d, sizeof b);
        if (d != d) b &= 0xfff0000000000000ULL; /* payload bits are not compared */
        errno = 0;
        float f = strtof(s, &end);
        int fe = errno, fn = (int)(end - s);
        memcpy(&fb, &f, sizeof fb);
        if (f != f) fb &= 0xffc00000U;
#if !defined(__linux__)
        /* ERANGE on underflow is implementation-defined (C99 7.20.1.3p10): glibc only; a
         * result at or below the least normal can be tiny before rounding */
        if ((b & 0x7fffffffffffffffULL) <= 0x0010000000000000ULL) de = 0;
        if ((fb & 0x7fffffffU) <= 0x00800000U) fe = 0;
#endif
        double a = atof(s);
        unsigned long long ab;
        memcpy(&ab, &a, sizeof ab);
        if (a != a) ab &= 0xfff0000000000000ULL;
        printf("[%s] d=%016llx end=%d erange=%d f=%08x end=%d erange=%d atof=%016llx\n", s, b, dn,
               de == ERANGE, fb, fn, fe == ERANGE, ab);
    }
    char *end;
    strtod("0x1p-3", 0);
    double z = strtod("xyz", &end);
    printf("noconv %d %d\n", z == 0, end[0] == 'x');
    return 0;
}
