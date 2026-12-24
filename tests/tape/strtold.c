#include <errno.h>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static void show_ld(const char *tag, const char *s) {
    char *end = 0;
    errno = 0;
    long double v = strtold(s, &end);
    int e = errno == ERANGE ? 1 : (errno != 0 ? 2 : 0);
    long off = end ? (long)(end - s) : -1;
    if (v != v) {
        printf("%s:nan:off=%ld:er=%d\n", tag, off, e);
    } else if (isinf((double)v)) {
        printf("%s:%cinf:off=%ld:er=%d\n", tag, v < 0.0L ? '-' : '+', off, e);
    } else {
        printf("%s:%.12g:off=%ld:er=%d\n", tag, (double)v, off, e);
    }
}

int main(void) {
    show_ld("ld0", "0");
    show_ld("ld1", "  -12.5");
    show_ld("ld2", "1.25e3tail");
    show_ld("ld3", "5e-2");
    show_ld("ld4", "0x1.8p+4");
    show_ld("ld5", "-0x1.fp-2!");
    show_ld("ld6", "   xyz");
    show_ld("ld7", "");
    show_ld("ld8", "inf");
    show_ld("ld9", "-INFINITY");
    show_ld("ld10", "nan");
    show_ld("ld11", "1e5000");
    show_ld("ld12", "1e-5000");

    char *end = 0;
    errno = 0;
    const char *s1 = "0x1.000000000000001p0!";
    long double w1 = strtold(s1, &end);
    printf("wide_prec:gt1=%d:off=%ld:er=%d\n", w1 > 1.0L, (long)(end - s1), errno == ERANGE);

#if LDBL_MANT_DIG >= 113
    const char *sq1 = "0x1.0000000000000001p0!";
    end = 0; errno = 0;
    long double q1 = strtold(sq1, &end);
    printf("quad_prec1:gt1=%d:off=%ld:er=%d\n", q1 > 1.0L, (long)(end - sq1), errno == ERANGE);

    const char *sq2 = "0x1.0000000000000000000000000001p0!";
    end = 0; errno = 0;
    long double q2 = strtold(sq2, &end);
    printf("quad_prec2:gt1=%d:off=%ld:er=%d\n", q2 > 1.0L, (long)(end - sq2), errno == ERANGE);
#endif

    const char *s2 = "0x1p+1100!";
    end = 0; errno = 0;
    long double w2 = strtold(s2, &end);
    printf("wide_exp:fin=%d:gt=%d:off=%ld:er=%d\n",
           w2 > 0.0L && w2 < (1.0L / 0.0L), w2 > 1e300L, (long)(end - s2), errno == ERANGE);

    const char *s3 = "1e4000";
    end = 0; errno = 0;
    long double w3 = strtold(s3, &end);
    printf("wide_dec:fin=%d:gt=%d:off=%ld:er=%d\n",
           w3 > 0.0L && w3 < (1.0L / 0.0L), w3 > 1e300L, (long)(end - s3), errno == ERANGE);

    const char *s4 = "1e-4935";
    end = 0; errno = 0;
    long double w4 = strtold(s4, &end);
    printf("wide_sub:gt0=%d:lt1=%d:off=%ld:er=%d\n",
           w4 > 0.0L, w4 < 1e-300L, (long)(end - s4), errno == ERANGE);

    return 0;
}
