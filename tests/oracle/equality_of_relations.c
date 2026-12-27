/* C99 6.5.8, 6.5.9: < > <= >= bind tighter than == and !=. Each line has the values of one pair of operands. */
/* Newer releases of clang refuse a < b < c without parentheses, unless its warning is off. */
#ifdef __clang__
#pragma clang diagnostic ignored "-Wparentheses"
#endif
#include <math.h>
#include <stdio.h>

#define EACH(a, b, c, d, s) \
    r[n++] = a < b != c < d; r[n++] = a > b == c > d; r[n++] = a <= b != c >= d; r[n++] = a >= b == c <= d; \
    r[n++] = s != a > b; r[n++] = s == a < b; r[n++] = s != a <= b; r[n++] = s == a >= b; \
    r[n++] = a < b != s; r[n++] = a >= b == s; r[n++] = s == a < b == s; r[n++] = s != a < b != c > d; \
    r[n++] = s == a < b < c; r[n++] = a == b < c == d; r[n++] = !s != a > b; r[n++] = -s == a > b; \
    r[n++] = s != a > b && c < d == s; r[n++] = s == a > b | c < d != s; r[n++] = s & a == b > c; r[n++] = s != a > b ? 3 : c < d != s; \
    r[n++] = s != a + 1 > b; r[n++] = s == a > b + 1; r[n++] = s + 1 != a < b; r[n++] = (s != a) > b; r[n++] = s != (a > b)

static void show(const char *name, int i, int j, int s, const int *r, int n) {
    printf("%s %d %d %d ", name, i, j, s);
    for (int k = 0; k < n; k++) putchar('0' + r[k]);
    putchar('\n');
}

/* Operands that are locals, file scope objects, members, elements, and values that are not of the type of s. */
#define FAMILY(NAME, T, V0, V1, V2) \
    static T NAME##_g, NAME##_v[3] = {V0, V1, V2}; \
    static struct { char pad; T m; } NAME##_r; \
    static void NAME(void) { \
        for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) for (int s = -1; s < 3; s++) { \
            int r[64], n = 0; \
            T a = NAME##_v[i], b = NAME##_v[j], *p = NAME##_v; \
            NAME##_g = a; NAME##_r.m = b; \
            EACH(a, b, b, a, s); \
            show(#T, i, j, s, r, n); n = 0; \
            EACH(NAME##_g, NAME##_r.m, p[j], *(p + i), s); \
            show(#T " objects", i, j, s, r, n); \
        } \
    }
FAMILY(t_int, int, -7, 0, 5)
FAMILY(t_unsigned, unsigned, 0, 1, 0xfffffff0u)
FAMILY(t_long, long long, -0x700000000ll, 0, 0x100000001ll)
FAMILY(t_ulong, unsigned long long, 0, 0x100000000ull, 0xfffffffffffffff0ull)
FAMILY(t_schar, signed char, -7, 0, 5)
FAMILY(t_ushort, unsigned short, 0, 1, 65535)
FAMILY(t_bool, _Bool, 0, 1, 1)
FAMILY(t_float, float, -1.5f, 0, 2.25f)
FAMILY(t_double, double, -1.5, 0, 2.25)

/* Pointers on the inner side, and a pointer test as the outer operand. */
static void pointers(void) {
    int v[3] = {0, 0, 0}, *none = 0;
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) for (int s = 0; s < 3; s++) {
        int *a = v + i, *b = v + j, r[16], n = 0;
        r[n++] = a < b != b < a; r[n++] = s != a > b; r[n++] = s == a <= b; r[n++] = a >= b == s;
        r[n++] = s == v + 1 > a; r[n++] = !a == a < b; r[n++] = (a == b) != a >= b; r[n++] = !none != b > a;
        show("pointer", i, j, s, r, n);
    }
}

/* Every operand of another type; NaN is in no order. */
static void mixed(void) {
    unsigned u = 0xffffffffu;
    unsigned long long w = 1ull << 40;
    long long l = -1;
    signed char c = -1;
    float f = 0.5f;
    double d = 0, nan = NAN;
    for (int s = -1; s < 3; s++) {
        int r[32], n = 0;
        r[n++] = s != u > 1; r[n++] = s == l < u; r[n++] = s != w > u; r[n++] = s == l > w; r[n++] = s != c < f; r[n++] = f > s != d < s;
        r[n++] = f == s < 1; r[n++] = d != f > s; r[n++] = l == s < 0; r[n++] = w != s > 0; r[n++] = u == s >= 0; r[n++] = c != s <= 1;
        r[n++] = nan < d != s < 0; r[n++] = s == nan >= d; r[n++] = nan != s < 1; r[n++] = 1 != s > 1; r[n++] = 0 == 3 > s; r[n++] = 2 > s != 1;
        show("mixed", 0, 0, s, r, n);
    }
}

static int taken(int x, int y) {
    int k = 0, n = 0, turns = 0;
    if (x < 0 != y < 0) n |= 1;
    if (!(x < 0 == y < 0)) n |= 2;
    while (turns++ < 9 && k != x > y) { n |= 4; k = x > y; }
    for (k = 0; k == x < 3 && k < 2; k++) n += 8;
    do n += 64; while (turns++ < 9 && n < 200 == x > 0);
    switch (0 + (x == y > 0)) { case 1: n |= 1024; break; default: n |= 2048; }
    return x < 0 != y < 0 ? n : -n;
}

int main(void) {
    t_int(); t_unsigned(); t_long(); t_ulong(); t_schar(); t_ushort(); t_bool(); t_float(); t_double();
    pointers();
    mixed();
    for (int x = -2; x < 4; x++) for (int y = -2; y < 4; y++) printf("taken %d %d %d\n", x, y, taken(x, y));
    return 0;
}
