/* strtoll, strtoull and atoll, and the unsigned result of strtoul. */
#include <stdio.h>
#include <stdlib.h>

struct Row { long long v; unsigned long long u; };

static unsigned long long twice(unsigned long long v) { return v * 2; }

int main(void) {
    const char *list = " 12,-34,0x1F,077";
    char *end;
    struct Row row = { strtoll("-9223372036854775808", 0, 10), strtoull("18446744073709551615", 0, 10) };
    long long v = strtoll(list, &end, 10);
    printf("%lld %d ", v, (int)(end - (char *)list));
    v = strtoll(end + 1, &end, 10);
    printf("%lld %c ", v, *end);
    v = strtoll(end + 1, &end, 0);
    printf("%lld %c ", v, *end);
    unsigned long long u = strtoull(end + 1, &end, 0);
    printf("%llu %d\n", u, *end);
    printf("%lld %llu\n", row.v, row.u);
    printf("%lld %lld %lld %lld\n", atoll("9223372036854775807"), atoll("\t +42x"), atoll("-4294967297"), atoll("x"));
    printf("%lld %llx %llu\n", strtoll("zz", 0, 36), strtoull("ffffffffffffffff", 0, 16), strtoull("-1", 0, 10));
    v = strtoll("none", &end, 10);
    printf("%lld %s\n", v, end);
    /* the results keep their sign and all 64 bits in an expression */
    printf("%d %d %d\n", strtoll("-1", 0, 10) < 0, strtoull("9223372036854775808", 0, 10) > 5, atoll("-5") < 0);
    printf("%llu %llu\n", strtoull("18446744073709551615", 0, 10) / 3, strtoull("18446744073709551615", 0, 10) >> 60);
    printf("%g %g %g\n", (double)strtoull("18446744073709551615", 0, 10), (double)strtoll("-3", 0, 10), (double)atoll("4294967296"));
    printf("%llu %d\n", twice(strtoull("4611686018427387904", 0, 10)), (int)atoll("4294967298"));
    double d = strtoul("18446744073709551615", 0, 10);
    printf("%g %d %lu %lu %llu\n", d, strtoul("9223372036854775808", 0, 10) > 5, strtoul("18446744073709551615", 0, 10) / 3,
           strtoul("18446744073709551615", 0, 10) % 10, (unsigned long long)strtoul("18446744073709551615", 0, 10) >> 60);
    return 0;
}
