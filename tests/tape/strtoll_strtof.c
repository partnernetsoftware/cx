#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned f32_bits(float v) {
    unsigned u = 0;
    memcpy(&u, &v, 4);
    return u;
}

int main(void) {
    int cases = 0;
    char *end = 0;

    /* 1. strtoll basic, negative, whitespace, endptr */
    long long v1 = strtoll("  -1234567890123xyz", &end, 10);
    if (v1 != -1234567890123LL || strcmp(end, "xyz") != 0) return 1;
    cases++;

    /* 2. strtoll base 0 hex / octal */
    if (strtoll("0x1a2b", &end, 0) != 0x1a2bLL || *end != 0) return 2;
    if (strtoll("077", &end, 0) != 63LL || *end != 0) return 3;
    cases++;

    /* 3. strtoll LLONG_MAX / LLONG_MIN */
    errno = 0;
    if (strtoll("9223372036854775807", 0, 10) != LLONG_MAX || errno != 0) return 4;
    if (strtoll("-9223372036854775808", 0, 10) != LLONG_MIN || errno != 0) return 5;
    cases++;

    /* 4. strtoll overflow / underflow */
    errno = 0;
    if (strtoll("9223372036854775808", 0, 10) != LLONG_MAX || errno != ERANGE) return 6;
    errno = 0;
    if (strtoll("-9223372036854775809", 0, 10) != LLONG_MIN || errno != ERANGE) return 7;
    cases++;

    /* 5. strtoull basic & hex */
    unsigned long long u1 = strtoull("0xffffffffffffffff!", &end, 16);
    if (u1 != ULLONG_MAX || *end != '!') return 8;
    cases++;

    /* 6. strtoull overflow */
    errno = 0;
    if (strtoull("18446744073709551616", 0, 10) != ULLONG_MAX || errno != ERANGE) return 9;
    cases++;

    /* 7. strtoull negative wrap */
    if (strtoull("-1", 0, 10) != ULLONG_MAX) return 10;
    cases++;

    /* 8. atoll basic & negative */
    if (atoll("  42949672960") != 42949672960LL) return 11;
    if (atoll("-9876543210") != -9876543210LL) return 12;
    cases++;

    /* 9. strtof basic & endptr */
    float f1 = strtof("  3.5f", &end);
    if (f1 != 3.5f || strcmp(end, "f") != 0) return 13;
    cases++;

    /* 10. strtof negative & scientific */
    float f2 = strtof("-1.25e2!", &end);
    if (f2 != -125.0f || *end != '!') return 14;
    cases++;

    /* 11. strtof hex float */
    float f3 = strtof("0x1.8p+3", &end);
    if (f3 != 12.0f || *end != 0) return 15;
    cases++;

    /* 12. strtof no-match sets endptr = nptr */
    const char *bad = "abc";
    float f4 = strtof(bad, &end);
    if (f4 != 0.0f || end != bad) return 16;
    cases++;

    /* 13. strtof overflow / underflow sets ERANGE */
    errno = 0;
    float fov = strtof("1e50!", &end);
    if (errno != ERANGE || *end != '!' || f32_bits(fov) != 0x7f800000u) return 17;
    errno = 0;
    float fun = strtof("1e-50!", &end);
    if (errno != ERANGE || *end != '!' || f32_bits(fun) != 0x00000000u) return 18;
    cases++;

    /* 14. strtof direct binary32 rounding (no double->float double rounding) */
    errno = 0;
    float fdr = strtof("0x1.0000010000000001p+0!", &end);
    if (errno != 0 || *end != '!' || f32_bits(fdr) != 0x3f800001u) return 19;
    cases++;

    /* 15. unevaluated sizeof return widths */
    if (sizeof(strtof("1.0", 0)) != 4) return 20;
    if (sizeof(strtoll("1", 0, 10)) != 8) return 21;
    if (sizeof(strtoull("1", 0, 10)) != 8) return 22;
    if (sizeof(atoll("1")) != 8) return 23;
    cases++;

    printf("TAPE_STRTOLL_STRTOF PASS cases=%d\n", cases);
    return 0;
}
