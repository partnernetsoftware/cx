/* __builtin_bswap16 returns uint16_t, which promotes to int. */
#include <stdio.h>

static unsigned one = 1;
static double half = 6.5;

int main(void) {
    long long wide = -__builtin_bswap16(one);
    long long mixed = __builtin_bswap16(one) - 300u;
    double real = __builtin_bswap16(0xff) * 0x10000u;
    printf("%lld %lld %g\n", wide, mixed, real);
    printf("%d %d\n", __builtin_bswap16(one) - 300 < 0, __builtin_bswap16(half));
    return 0;
}
