/* Semantic matrix for comparisons in conditions (tools/check-tape-cond-branch.cx): each of the six comparisons with a
 * variable on the right and three with a constant, plain and under "!" and "!!", alone, as each side of "&&" and "||", nested,
 * as the condition of if/while/do/for/?: and as a value, for signed and unsigned integers of each width, float, double (also
 * NaN) and pointers.  The output must equal the C reference's. */
#include <stdio.h>
static unsigned long acc = 1;
static int hits;
static void mix(long v) { acc = acc * 1000003 + (unsigned long)v; }
static int t(int v) { hits++; return v; }

#define FORMS(C, D) do { int n; \
    if (C) mix(1); else mix(2); \
    if (!(C)) mix(3); else mix(4); \
    if (!!(C)) mix(5); \
    if ((C) || t(D)) mix(6); else mix(7); \
    if (!(C) || t(D)) mix(8); else mix(9); \
    if ((C) && t(D)) mix(10); else mix(11); \
    if (!(C) && t(D)) mix(12); else mix(13); \
    if (t(D) || !(C)) mix(14); else mix(15); \
    if (!((C) || t(D))) mix(16); else mix(17); \
    if (!((C) && t(D))) mix(18); else mix(19); \
    if (((C) || t(D)) && (!(C) || t(!(D)))) mix(20); else mix(21); \
    if (((C) && t(D)) || ((D) && !(C)) || t(0)) mix(22); else mix(23); \
    if (!(!(C) || !(D)) || (!(D) && !(C))) mix(24); else mix(25); \
    if ((C) ? t(D) : !(C) || t(D)) mix(26); else mix(27); \
    mix((C) || t(D)); mix(!(C) || t(D)); mix((C) && t(D)); mix(!(C)); mix(!!(C)); mix((C) + 2 * !(C)); \
    n = (C) || (D); mix(n); n = !((C) && (D)); mix(n); \
    n = 0; while (n < 3 && (!(C) || t(D))) n++; mix(n); \
    n = 0; do n++; while (n < 3 && !((C) || t(D))); mix(n); \
    for (n = 0; !(n >= 4 || ((C) && !(D))); n++) {} mix(n); \
    mix((C) || (D) ? n : -n); mix(!(C) ? n : -n); mix(hits); \
} while (0)

#define EACH(NAME, T, K) \
static int NAME##_last(T a, T b) { return a < b || !(a <= b); } \
static void NAME(T a, T b, int d) { \
    FORMS(a == b, d); FORMS(a != b, d); FORMS(a < b, d); FORMS(a <= b, d); FORMS(a > b, d); FORMS(a >= b, d); \
    FORMS(a == K, d); FORMS(a < K, d); FORMS(a >= K, d); \
    FORMS(K >= a, a < b); FORMS(a < b, a == K); FORMS((a < b) == (b < K), d); FORMS(a, a > b); \
    mix(NAME##_last(a, b)); \
    mix((long)(a + K)); mix((long)((a + b) * 3 - K)); mix((long)(a - (b + K))); mix((long)(K - a)); mix((long)((a < b) + K)); \
}
EACH(schar, signed char, 3)
EACH(uchar, unsigned char, 200)
EACH(ushort, unsigned short, 65535)
EACH(sint, int, -1)
EACH(uint, unsigned, 2147483648u)
EACH(slong, long long, -4294967296LL)
EACH(ulong, unsigned long long, 9223372036854775808ULL)
EACH(dbl, double, 2.5)
EACH(flt, float, -0.5f)

static void nans(double a, double b, int d) {
    FORMS(a == b, d); FORMS(a != b, d); FORMS(a < b, d); FORMS(a <= b, d); FORMS(a > b, d); FORMS(a >= b, d); FORMS(a, d); FORMS(d, a < b);
}

static void pointers(char *a, char *b, int d) {
    FORMS(a == b, d); FORMS(a != b, d); FORMS(a < b, d); FORMS(a >= b, d); FORMS(a == 0, d); FORMS(a != 0, d); FORMS(!a, b != a);
}

int main(void) {
    static const long long v[] = {0, 1, 3, -1, -7, 200, 65535, 2147483648LL, -4294967296LL, (-9223372036854775807LL - 1)};
    static char s[4];
    char *p[] = {0, s, s + 1};
    enum { N = sizeof v / sizeof *v };
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            for (int d = 0; d < 2; d++) {
                schar(v[i] % 100, v[j] % 100, d); uchar(v[i], v[j], d);
                ushort(v[i], v[j], d);
                sint(v[i] % 100000000, v[j] % 100000000, d); uint(v[i], v[j], d);
                slong(v[i] / 16, v[j] / 16, d); ulong(v[i], v[j], d);
                dbl(v[i] / 1024, v[j] / 1024, d); flt(v[i] % 1000, v[j] % 1000, d);
            }
    {
        volatile double zero = 0;
        double nan = zero / zero;
        for (int d = 0; d < 2; d++) { nans(nan, 1, d); nans(-1, nan, d); nans(nan, nan, d); nans(-zero, zero, d); }
    }
    printf("%lu\n", acc);
    for (int i = 0; i < 9; i++) pointers(p[i / 3], p[i % 3], i & 1);
    printf("%lu %d\n", acc, hits);
    return 0;
}
