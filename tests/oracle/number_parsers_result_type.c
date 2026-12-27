/* C99 7.20.1: strtol and atol give a long, strtoul an unsigned long. Each result is an operand with no other type about. */
#include <stdio.h>
#include <stdlib.h>
#if defined(_WIN32) && !defined(__cx__)
/* long has 32 bits for the reference compiler there and 64 for cx: the reference takes the functions of the wider type. */
#define strtol strtoll
#define strtoul strtoull
#define atol atoll
#endif
typedef long long wide;
#define SHOW(e) printf("%d: %lld %lld %lld %d %d\n", ++row, (wide)((e) / 2), (wide)((e) >> 1), (wide)((e) * 3 - 1), 0 * (e) - 1 <= 0, !(e))
static int row;
static wide pass(wide v) { return v; }
static wide give(const char *s) { return strtol(s, 0, 10); }
int main(void) {
    const char *big = "5000000000", *neg = "-5000000000", *hex = "0xffffffff", *max = "4294967295", *low = "4294967296";
    char *end;
    SHOW(strtol(big, &end, 10)); SHOW(strtol(neg, 0, 10)); SHOW(strtol(hex, 0, 0)); SHOW(strtol(max, 0, 10)); SHOW(strtol(low, 0, 10));
    SHOW(strtoul(big, &end, 10)); SHOW(strtoul(neg, 0, 10)); SHOW(strtoul(hex, 0, 16)); SHOW(strtoul("-1", 0, 10)); SHOW(strtoul(low, 0, 10));
    SHOW(strtoll(big, &end, 10)); SHOW(strtoll(neg, 0, 10)); SHOW(strtoull(big, &end, 10)); SHOW(strtoull("-1", 0, 10));
    SHOW(atol(big)); SHOW(atol(neg)); SHOW(atoll(big)); SHOW(atoll(neg)); SHOW(atoi("-7"));
    wide sum = 0, a[2] = {strtol(big, 0, 10) - 1, -strtol(big, 0, 10)};
    for (int i = 0; i < 3; i++) sum += strtol(big, 0, 10) + i;
    int n = 0;
    if (strtol(low, 0, 10)) n |= 1;
    if (strtoul(low, 0, 10) && !strtol("0", 0, 10)) n |= 2;
    while (strtol(low, 0, 10) != 0 && n < 4) n += 4;
    if (strtoul("-1", 0, 10) > 4294967295u) n |= 16;
    printf("%lld %lld %lld %lld %d\n", sum, a[0], a[1], (wide)(strtol(big, 0, 10) % 1000003), n);
    printf("%lld %lld %.1f %.1f\n", pass(strtol(big, 0, 10) + 1), give(neg) / 2, strtol(big, 0, 10) / 2.0, (double)strtoul("-1", 0, 10));
    printf("%lld %llu\n", (wide)(n ? strtol(big, 0, 10) / 2 : 0), (unsigned long long)~strtoul(big, 0, 10));
    return 0;
}
