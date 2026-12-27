/* An int constant shifted into the sign bit is a negative int. GNU C defines
 * it: GCC does not use the latitude of C99 6.5.7p4 for signed `<<`. */
#include <stdio.h>

static long long s_shift = 1 << 31;
static int s_less = (1 << 31) < 0;
static long long s_back = 1 << 31 >> 31;
static long long s_byte = 0xff << 24;
static double d_shift = 1 << 31;
static long long s_unsigned = 1u << 31;
static long long s_wide = 1LL << 31;
static long long s_table[2] = { 2 << 30, 1 << 30 };
enum { E_LESS = (1 << 31) < 0, E_SHIFT = 1 << 31 };

int main(void) {
    int one = 1, hit = 0;
    long long v = -2147483647 - 1;
    switch (v) { case 1 << 31: hit = 1; }
    printf("%lld %d %lld %lld %.17g\n", s_shift, s_less, s_back, s_byte, d_shift);
    printf("%lld %lld %lld %lld\n", s_unsigned, s_wide, s_table[0], s_table[1]);
    printf("%d %d %d %d\n", E_LESS, E_SHIFT < 0, hit, s_shift == (one << 31));
    return 0;
}
