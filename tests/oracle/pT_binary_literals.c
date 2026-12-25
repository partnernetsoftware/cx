/* GNU binary integer literals: value, type for every suffix, and use in constants and conditions. */
#include <stdio.h>

#define TYPE(x) _Generic((x), int: "i", unsigned: "u", long: "l", unsigned long: "ul", long long: "ll", unsigned long long: "ull")

#if 0b1010 != 10 || 0B11u != 3 || 0b0 || ~0b0 != -1
#error "binary literals in #if"
#endif

enum { MASK = 0b1100, TOP = 0B111 << 3 };
static int table[0b101] = {0b1, 0B10, [0b11] = 0b1111};
static unsigned long long wide = 0b1111111111111111111111111111111111111111111111111111111111111111ULL;
struct flags { unsigned a : 0b11; unsigned b : 0b101; };

static int pick(int x) {
    switch (x) { case 0b0: return 1; case 0b10: return 2; case 0B100: return 3; }
    return 0;
}

int main(void) {
    printf("%d %d %d %d\n", 0b0, 0b1, 0B101, 0b10-2);
    printf("%s %s %s %s %s\n", TYPE(0b1), TYPE(0b1u), TYPE(0B1U), TYPE(0b1ll), TYPE(0B1LL));
    printf("%s %s %s %s\n", TYPE(0b1ull), TYPE(0b1ULL), TYPE(0b1llu), TYPE(0B1LLU));
    /* like hexadecimal, an unsuffixed literal takes the unsigned type of its rank before the next rank */
    printf("%s %s\n", TYPE(0b1111111111111111111111111111111), TYPE(0b10000000000000000000000000000000));
    printf("%s\n", TYPE(0b1000000000000000000000000000000000000000000000000000000000000000LL));
    printf("%d %d %d\n", (int)sizeof(0b1), (int)sizeof(0b1LL), (int)sizeof(0b100000000000000000000000000000000));
    printf("%lld %d\n", 0b100000000000000000000000000000000LL, 0b10000000000000000000000000000000 > 0);
    printf("%d %d %d %d %d %d\n", MASK, TOP, table[0], table[1], table[0b11], (int)(sizeof table / sizeof table[0]));
    printf("%llu %d\n", wide, -0b11 < 0);
    printf("%d %d %d %d\n", pick(0), pick(2), pick(4), pick(1));
    struct flags f = {0b110, 0b10101};
    printf("%d %d\n", (int)f.a, (int)f.b);
    int s = 0;
    for (int i = 0b0; i < 0b1000; i++) s += i & 0b11 ? 0b1 : 0x10;
    printf("%d %d\n", s, 0b1 ? 0b10 : 0b11);
    s |= 0b1000000000; s <<= 0b1;
    printf("%d %.1f\n", s, 0b11 * 0.5);
    return 0;
}
