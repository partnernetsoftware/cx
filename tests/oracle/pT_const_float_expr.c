/* Floating operands in constant expressions: static initializers of integer objects, enumerators, array
   bounds, bit-field widths, case labels.  Each value is exact in the type of its operands. */
#include <float.h>
#include <math.h>
#include <stdio.h>

static signed char sc = (signed char)-128.9;
static unsigned char uc = (unsigned char)255.9;
static short sh = (short)-32768.5;
static unsigned short us = 65535.99;
static int in = (int)-3.9, zero = (int)-0.9, plain = 2.75;
static unsigned un = (unsigned)4294967295.5, uzero = (unsigned)-0.5;
static long long ll = (long long)-9223372036854775808.0, big = (long long)9007199254740993.0;
static unsigned long long ull = (unsigned long long)18446744073709549568.0;
static _Bool yes = 0.25, no = -0.0, nan_true = 0.0 / 0.0;
static int list[] = { (int)1.9, 2.9, [4] = (int)(0.1 + 0.2 == 0.3), 1.5F * 2 };
static struct { char c; int v; struct { short s; } in; unsigned bits : 5; } rec = { 65.7, (int)1e9, { -7.5 }, 17.9 };

static int cmp[] = { 1.0 == 1.0, 1.0 != 1.0, 1.0 < 2, 2.0F <= 2.0, 3 > 2.5, -1.0 >= 1.0, -0.0 == 0.0,
                     0.1F == 0.1, 0.1 == 0.1L, (float)0.1 == 0.1F, (double)0.1F == 0.1F, 1e-400L > 0,
                     1.0 / 0.0 > DBL_MAX, 0.0 / 0.0 == 0.0 / 0.0, 0.0 / 0.0 != 0.0 / 0.0, 0.0 / 0.0 < 1 };
static int logic[] = { !0.5, !0.0, 0.5 && 2, 0.0 || 0, 1 || 1 / 0.0, 0.0 && 1, 0.5 ? 3 : 4, 0.0 ? 3 : 4,
                       (1 ? 2.5 : 1) == 2.5, (0 ? 2.5 : 1) == 1.0, (int)(1 ? 7 : 8.5) };
static int arith[] = { (int)(7.5 + 0.5), (int)(7.5 - 0.75), (int)(-2.5 * 3), (int)(7 / 2.0), (int)(7 / 2),
                       (int)(1.0F / 3 * 3e8F), (int)(16777217.0F - 16777216.0F), (int)(16777217 + 0.0F - 16777216) };
static int limits[] = { FLT_EPSILON + 1.0F > 1.0F, FLT_EPSILON / 2 + 1.0F > 1.0F, DBL_EPSILON + 1 > 1,
                        DBL_EPSILON / 2 + 1 > 1, DBL_MIN / 2 > 0, 0x1p-1074 / 2 > 0, 0x1p-1074 / 2 == 0,
                        FLT_MAX * 2 == INFINITY, DBL_MAX * 2 == HUGE_VAL, FLT_MIN > 0, 0x1.8p1 == 3 };
/* long double has 53, 64 or 113 significant bits */
static int wide[] = { LDBL_MANT_DIG == 53 || 1.0L - 0x1p-64L < 1.0L, LDBL_MANT_DIG != 113 || 1.0L - 0x1p-113L < 1.0L,
                      1.0L - 0x1p-120L == 1.0L, (0x1p100L + 1.5L) - 0x1p100L <= 1.5L, 1.0L / 3 * 3 == 1.0L };
static int digits[] = { (int)08.5, (int)019e1, (int).5e1, (int)1.e2, (int)0x.8p4, (int)5e0, (int)100000000000000000000.0e-12 };
static double kept = (int)2.9 + 0.25;
static unsigned long long conv = 18446744073709551615ULL == 18446744073709551616.0;
static int rounded[] = { 9007199254740993LL == 9007199254740992.0, 16777217 == 16777216.0F, (float)16777217 == 16777217 };

enum E { A = (int)3.9, B, C = -(int)2.5, D = 1.5 > 1, F = (int)(0.7 + 0.1) * 10 + (int)8.0F, BIG = (unsigned)4e9 };
static char bound[(int)3.5 + 1];
static char plane[(int)2.0][2 + (int)1.9];
struct Bits { unsigned a : (int)3.9; unsigned b : 1 + (int)2.1; };
typedef int Vec[(int)(1.5 * 2)];

static int choose(int n) {
    switch (n) {
    case (int)1.9: return 10;
    case (int)-2.9: return 20;
    case 2.5 > 2 ? 5 : 6: return 30;
    }
    return 0;
}

int main(void) {
    static int local = (int)6.99, table[(int)2.5] = { (int)1.1, 9.9 };
    char automatic[(int)5.5];
    enum { INNER = (int)4.4 };
    printf("%d %d %d %d %d %d %d %u %u\n", sc, uc, sh, us, in, zero, plain, un, uzero);
    printf("%lld %lld %llu %d %d %d\n", ll, big, ull, yes, no, nan_true);
    for (int i = 0; i < 6; i++) printf("%d ", list[i]);
    printf("| %d %d %d %d\n", rec.c, rec.v, rec.in.s, (int)rec.bits);
    for (int i = 0; i < (int)(sizeof cmp / sizeof *cmp); i++) printf("%d", cmp[i]);
    for (int i = 0; i < (int)(sizeof logic / sizeof *logic); i++) printf(" %d", logic[i]);
    printf("\n");
    for (int i = 0; i < (int)(sizeof arith / sizeof *arith); i++) printf("%d ", arith[i]);
    for (int i = 0; i < (int)(sizeof limits / sizeof *limits); i++) printf("%d", limits[i]);
    for (int i = 0; i < (int)(sizeof digits / sizeof *digits); i++) printf(" %d", digits[i]);
    for (int i = 0; i < 5; i++) printf(" %d", wide[i]);
    printf("\n%.2f %llu %d%d%d\n", kept, conv, rounded[0], rounded[1], rounded[2]);
    printf("%d %d %d %d %d %u %d\n", A, B, C, D, F, (unsigned)BIG, INNER);
    printf("%d %d %d %d\n", (int)sizeof bound, (int)sizeof plane, (int)sizeof(Vec), (int)sizeof(struct Bits));
    printf("%d %d %d %d\n", choose(1), choose(-2), choose(5), choose(6));
    automatic[4] = 1;
    printf("%d %d %d %d %d\n", local, table[0], table[1], (int)sizeof automatic, automatic[4]);
    return 0;
}
