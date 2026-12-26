/* C11 6.5.1.1p3: a generic selection has the type and the value of the expression that it selects, so
 * one that selects a constant or the address of an object can stand where a constant is needed. */
#include <stdio.h>

typedef struct { const char *name; double weight; int *cell; } Row;
typedef struct { unsigned low : _Generic(1, int: 3, default: 5); unsigned rest : 9; } Bits;
enum { FROM_INT = _Generic(1, int: 7, default: 2), FROM_LONG = _Generic(1LL, int: 1, long long: 11) };

static int cells[4] = {10, 20, 30, 40};
static int one = 5;
static double weight = _Generic(1u, unsigned: 2.5, default: 1);
static float third = _Generic(1, int: 0.75f, default: 1);
static double negative = -_Generic(1, int: 1.5, default: 1);
static int *direct = _Generic(1, int: &one, default: 0);
static int *inner = _Generic(1, int: _Generic(1u, unsigned: &one, default: 0), default: 0);
static int *grouped = (_Generic(1, unsigned: 0, default: &one));
static int *decayed = _Generic(1, int: cells + 2, default: 0);
static const char *text = _Generic(1, int: "ab", default: "c");
static long long wide = _Generic(1LL, long long: 0x123456789LL, default: 0);
static unsigned long long top = _Generic(1, int: ~0ull, default: 0);
static int above = _Generic(1, int: 0u, default: 1) - 1 > 0;
static int below = _Generic(1u, int: 0u, default: 0) - 1 < 0;
int sized[_Generic(1, int: 2u, default: 1) - 3 > 0 ? 6 : 4];
static Row rows[2] = {
    {_Generic(1, int: "x", default: "y"), _Generic(1, int: .5, default: 2), _Generic(1, int: &one, default: 0)},
    {"z", _Generic(1, unsigned: .5, default: 2), _Generic(1, int: cells, default: 0)}
};

static int label(int value) {
    switch (value) {
    case _Generic(1, int: 3, default: 4): return 1;
    case _Generic('a', char: 5, default: 6) + 1: return 2;
    default: return 0;
    }
}

int main(void) {
    static int *kept = _Generic(1, int: &one, default: 0);
    static const char *tail = _Generic(1, int: "cd", default: "e");
    static float small = _Generic(1, int: -1.25f, default: 1);
    int bound[_Generic(1, int: 3, default: 4)];
    unsigned all = 15;
    Bits bits = {0, 0};
    bits.low = all & 7;
    bits.low++;
    bits.low += 6;
    bits.rest = 300;
    printf("%d %d %d %d\n", FROM_INT, FROM_LONG, (int)(sizeof bound / sizeof bound[0]),
           (int)(sizeof sized / sizeof sized[0]));
    printf("%u %u\n", (unsigned)bits.low, (unsigned)bits.rest);
    printf("%g %g %g %g\n", weight, (double)third, negative, (double)small);
    printf("%d %d %d %d %d\n", *direct, *inner, *grouped, *decayed, *kept);
    printf("%s %s\n", text, tail);
    printf("%lld %llu %d %d\n", wide, top, above, below);
    printf("%s %g %d %s %g %d\n", rows[0].name, rows[0].weight, *rows[0].cell,
           rows[1].name, rows[1].weight, rows[1].cell[1]);
    printf("%d %d %d\n", label(3), label(7), label(4));
    return 0;
}
