#include <stdio.h>

/* A compound assignment leaves its object with a value of the object's type: every operator, on a parameter, a local
 * and a static, with a constant and with a variable on the right, starting below and above zero, and read as a wider
 * integer, as a floating value, in a comparison and as an index. */

typedef long long I64;

#define CASE(NAME, TYPE, OP, RIGHT) \
    static I64 NAME##_wide(TYPE p, int q) { p OP RIGHT; return p; } \
    static double NAME##_real(TYPE p, int q) { p OP RIGHT; return p; } \
    static int NAME##_less(TYPE p, int q, I64 z) { p OP RIGHT; return (p < z) + 2 * (p == z); } \
    static I64 NAME##_local(int v, int q) { TYPE p = v; p OP RIGHT; return p; } \
    static I64 NAME##_static(int v, int q) { static TYPE p; p = v; p OP RIGHT; return p; } \
    static void NAME(const char *what, int start, int q) { \
        I64 z = NAME##_local(start, q); \
        printf("%s %d %d: %lld %g %d %lld %lld\n", what, start, q, NAME##_wide(start, q), NAME##_real(start, q), \
               NAME##_less(start, q, z), z, NAME##_static(start, q)); \
    }

#define OPERATORS(NAME, TYPE) \
    CASE(NAME##_add, TYPE, +=, q) CASE(NAME##_add_c, TYPE, +=, -3) CASE(NAME##_sub, TYPE, -=, q) CASE(NAME##_sub_c, TYPE, -=, 9) \
    CASE(NAME##_mul, TYPE, *=, q) CASE(NAME##_mul_c, TYPE, *=, -3) CASE(NAME##_div, TYPE, /=, q) CASE(NAME##_div_c, TYPE, /=, -2) \
    CASE(NAME##_mod, TYPE, %=, q) CASE(NAME##_mod_c, TYPE, %=, 3) CASE(NAME##_and, TYPE, &=, q) CASE(NAME##_and_c, TYPE, &=, 2) \
    CASE(NAME##_or, TYPE, |=, q) CASE(NAME##_or_c, TYPE, |=, -8) CASE(NAME##_xor, TYPE, ^=, q) CASE(NAME##_xor_c, TYPE, ^=, -8) \
    CASE(NAME##_shr, TYPE, >>=, (q & 3)) CASE(NAME##_shr_c, TYPE, >>=, 1) \
    static void NAME(int start, int q) { \
        NAME##_add(#TYPE " +=", start, q); NAME##_add_c(#TYPE " += -3", start, q); \
        NAME##_sub(#TYPE " -=", start, q); NAME##_sub_c(#TYPE " -= 9", start, q); \
        NAME##_mul(#TYPE " *=", start, q); NAME##_mul_c(#TYPE " *= -3", start, q); \
        NAME##_div(#TYPE " /=", start, q); NAME##_div_c(#TYPE " /= -2", start, q); \
        NAME##_mod(#TYPE " %=", start, q); NAME##_mod_c(#TYPE " %= 3", start, q); \
        NAME##_and(#TYPE " &=", start, q); NAME##_and_c(#TYPE " &= 2", start, q); \
        NAME##_or(#TYPE " |=", start, q); NAME##_or_c(#TYPE " |= -8", start, q); \
        NAME##_xor(#TYPE " ^=", start, q); NAME##_xor_c(#TYPE " ^= -8", start, q); \
        NAME##_shr(#TYPE " >>=", start, q); NAME##_shr_c(#TYPE " >>= 1", start, q); \
    }

OPERATORS(as_int, int)
OPERATORS(as_short, short)
OPERATORS(as_schar, signed char)
OPERATORS(as_wide, I64)
OPERATORS(as_unsigned, unsigned)
OPERATORS(as_uchar, unsigned char)

/* << of a value below zero is undefined, one into the sign bit too: unsigned only, then read as int */
static I64 shifted(unsigned p, int q) { p <<= q; return (int)p; }
static I64 shifted_narrow(unsigned short p, int q) { p <<= q; return p; }

static int table[16] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
static int index_add(int p, int q) { int *middle = table + 8; p += q; return middle[p]; }
static int index_mul(int p, int q) { int *middle = table + 8; p *= q; return *(middle + p); }
static int index_and(int p, int q) { int *middle = table + 8; p &= q; return middle[p]; }

int main(void) {
    static const int starts[] = {-7, 5}, rights[] = {-3, 2};
    for (int i = 0; i < 2; i++)
        for (int k = 0; k < 2; k++) {
            int start = starts[i], q = rights[k];
            as_int(start, q);
            as_short(start, q);
            as_schar(start, q);
            as_wide(start, q);
            as_unsigned(start, q);
            as_uchar(start, q);
        }
    printf("<< %lld %lld %lld\n", shifted(5, 31), shifted(3, 4), shifted_narrow(65535, 3));
    fflush(stdout); /* a lost sign makes these leave the table */
    printf("index %d %d %d\n", index_add(5, -8), index_mul(-2, 3), index_and(-7, -2));
    return 0;
}
