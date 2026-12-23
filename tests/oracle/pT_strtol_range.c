/* strtol and strtoul: out-of-range values, the end pointer after "0x", white
 * space, and a base that is not allowed. inttypes.h reads through the same code. */
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

static char mark[1];

static void show(const char *s, int base) {
    char *end[4] = { mark, mark, mark, mark };
    long long v[4];
    int err[4];
    int valid_base = (base == 0 || (base >= 2 && base <= 36));
    errno = 0; v[0] = strtol(s, &end[0], base); err[0] = errno;
    errno = 0; v[1] = (long long)strtoul(s, &end[1], base); err[1] = errno;
    errno = 0; v[2] = strtoimax(s, &end[2], base); err[2] = errno;
    errno = 0; v[3] = (long long)strtoumax(s, &end[3], base); err[3] = errno;
    printf("%d:", base);
    for (int i = 0; i < 4; i++) {
        int e = (valid_base && end[i] == (char *)s && err[i] == EINVAL) ? 0 : err[i];
        printf(" %lld,%s,%d", v[i], e == ERANGE ? "range" : e == EINVAL ? "inval" : e ? "other" : "ok",
               e == EINVAL ? -1 : (int)(end[i] - (char *)s));
    }
    printf("\n");
}

int main(void) {
    static const struct { const char *s; int base; } t[] = {
        { "9223372036854775807", 10 }, { "9223372036854775808", 10 }, { "-9223372036854775808", 10 },
        { "-9223372036854775809", 0 }, { "18446744073709551615", 10 }, { "18446744073709551616", 10 },
        { "-18446744073709551615", 10 }, { "-18446744073709551616", 10 }, { "99999999999999999999x", 10 },
        { "-99999999999999999999", 10 }, { "7fffffffffffffff", 16 }, { "8000000000000000", 16 },
        { "0xffffffffffffffff", 0 }, { "0x10000000000000000", 0 }, { "-0x8000000000000000", 16 },
        { "0777777777777777777777", 0 }, { "01777777777777777777777", 0 }, { "02000000000000000000000", 0 },
        { "3w5e11264sgsf", 36 }, { "3w5e11264sgsg", 36 }, { "zzzzzzzzzzzzzzzzzzzz", 36 },
        { "1111111111111111111111111111111111111111111111111111111111111111", 2 },
        { "10000000000000000000000000000000000000000000000000000000000000000", 2 },
        { "0x", 16 }, { "0X", 0 }, { "-0x", 16 }, { "0xg", 16 }, { "0xg", 0 }, { "0x1g", 0 }, { "x1", 16 },
        { " \t\n\v\f\r7", 10 }, { "\b7", 10 }, { "", 10 }, { "+", 10 }, { "- 1", 10 }, { "+-1", 10 },
        { "0", 0 }, { "-0", 10 }, { "09", 0 }, { "08", 8 }, { "102", 2 }, { "Zz", 36 }, { "-1", 10 }, { "abc", 10 },
        { "12", 1 }, { "12", 37 }, { "12", -2 },
    };
    for (unsigned i = 0; i < sizeof t / sizeof *t; i++) show(t[i].s, t[i].base);
    errno = 7;
    long v = strtol("12", 0, 10);
    printf("%ld %d ", v, errno);
    v = strtol("99999999999999999999", 0, 10);
    printf("%ld %d %lu\n", v, errno == ERANGE, strtoul("-1", 0, 10));
    return 0;
}
