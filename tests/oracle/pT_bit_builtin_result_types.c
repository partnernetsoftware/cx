/* The value of a bit builtin has the type of its declaration: int for the counts and the overflow flags,
 * uint32_t and uint64_t for the byte swaps.  Arguments convert to the parameter types. */
#include <stdio.h>

static unsigned one = 1;
static unsigned long long big = 0x80;
static double half = 6.5;
static float third = 3.25f;
struct rec { unsigned u; long long s; double d; unsigned bits : 32; };
static struct rec g_rec;

static long long wide(long long v) { return v; }
static double real(double v) { return v; }
static unsigned swapped(unsigned v) { return -__builtin_bswap32(v); }
static long long widened(unsigned v) { return -__builtin_bswap32(v); }

int main(void) {
    /* unsigned int: negation, wrap-around, comparison, shifts, division and widening */
    printf("%lld %lld\n", wide(-__builtin_bswap32(one)), wide(~__builtin_bswap32(one)));
    printf("%lld %lld\n", wide(__builtin_bswap32(one) * 256), wide(__builtin_bswap32(one) - 0x01000001));
    printf("%d %d\n", __builtin_bswap32(one) - 0x01000001 < 0, -1 < __builtin_bswap32(one));
    printf("%lld %lld\n", wide(__builtin_bswap32(0xff) << 4), wide(__builtin_bswap32(0xff) + __builtin_bswap32(0xff)));
    printf("%lld %lld\n", wide(__builtin_bswap32(0xff) / -8), wide(-3 % __builtin_bswap32(one)));
    printf("%g %g\n", real(-__builtin_bswap32(one)), real(__builtin_bswap32(one) - 0x01000001));
    printf("%lld %lld\n", wide(one ? -5 : __builtin_bswap32(one)), wide(one ? __builtin_bswap32(one) : -5));
    printf("%u %lld\n", swapped(one), widened(one));

    /* unsigned long long: comparison, right shift, division, remainder and conversion to double */
    printf("%d %d\n", __builtin_bswap64(big) < 5, -1 < __builtin_bswap64(big));
    printf("%llu %llu\n", (unsigned long long)(__builtin_bswap64(big) >> 60),
           (unsigned long long)(__builtin_bswap64(big) / 3));
    printf("%llu %g %g\n", (unsigned long long)(__builtin_bswap64(big) % 1000), real(__builtin_bswap64(big)),
           (double)(float)__builtin_bswap64(big));

    /* int: with an unsigned operand the result is unsigned int */
    printf("%lld %lld\n", wide(__builtin_clz(one) - 40u), wide(__builtin_clzll(big) - 100u));
    printf("%lld %lld\n", wide(__builtin_ctz(one) - 1u), wide(__builtin_ctzll(big) - 8u));
    printf("%lld %lld\n", wide(__builtin_popcount(one) - 2u), wide(__builtin_popcountll(big) - 2u));
    printf("%d %d\n", __builtin_clz(one) - 40 < 0, __builtin_popcountl(3) - 5u > 0);
    unsigned u;
    int i;
    printf("%lld ", wide(__builtin_uadd_overflow(one, 1, &u) - 1u));
    printf("%lld ", wide(__builtin_smul_overflow(1 << 30, 4, &i) - 2u));
    printf("%lld ", wide(__builtin_add_overflow(one, 1, &u) - 1u));
    printf("%lld\n", wide(-__builtin_mul_overflow(1 << 30, 4, &i) - 1u));

    /* stored, compound and as arguments */
    static long long s_wide;
    long long total = 0, list[2] = {-__builtin_bswap32(one), __builtin_clz(one) - 40u};
    s_wide = -__builtin_bswap32(one);
    g_rec.u = -__builtin_bswap32(one);
    g_rec.s = -__builtin_bswap32(one);
    g_rec.d = -__builtin_bswap32(one);
    g_rec.bits = __builtin_bswap32(one) - 0x01000001;
    total += -__builtin_bswap32(one);
    total -= __builtin_clz(one) - 40u;
    printf("%lld %lld %lld %lld\n", s_wide, total, list[0], list[1]);
    printf("%u %lld %g %u\n", g_rec.u, g_rec.s, g_rec.d, g_rec.bits);
    switch (__builtin_bswap32(one) - 0x01000001) {
    case 0xffffffffu: puts("wrapped"); break;
    default: puts("not wrapped"); break;
    }

    /* a floating argument converts to the unsigned parameter */
    printf("%d %d %d\n", __builtin_popcount(half), __builtin_ctzll(third + 0.75f), __builtin_clz(half));
    printf("%x %llx\n", __builtin_bswap32(half), (unsigned long long)__builtin_bswap64(third));
    return 0;
}
