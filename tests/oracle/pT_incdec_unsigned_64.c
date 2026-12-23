/* The value of ++ / -- on an unsigned 64-bit variable is unsigned: with the top bit set it must
 * compare, divide, take a remainder, shift and convert as such.  Locals, parameters, file-scope and
 * static variables, prefix and postfix, alone in parentheses and inside a larger expression.
 * A loop such as for (i = 3; --i < 3; ) must stop after index 0. */
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>

#define TOP 0x8000000000000000ull

unsigned long long g_open;
static size_t g_static;

#define USES(v) do { \
    v = 0; printf("%d ", (--v) > 0); \
    printf("%d ", (v--) > 5); \
    v = TOP; printf("%llu ", (unsigned long long)((v++) / 3)); \
    printf("%llu ", (unsigned long long)(v++ % 10)); \
    printf("%llu ", (unsigned long long)(--v >> 1)); \
    printf("%.0f ", (double)(v--)); \
    v = TOP - 1; printf("%d ", ++v < 9 ? 1 : 2); \
    printf("%d ", 3 < v--); \
    printf("%llu\n", (unsigned long long)v); \
} while (0)

static double as_double(double d) { return d; }
static double returned(unsigned long long v) { return v++; }

static void parameter(uint64_t v) { USES(v); }
static void on_stack(int a, int b, int c, int d, int e, int f, int g, size_t v) {
    USES(v);
    printf("%d\n", a + b + c + d + e + f + g);
}

int main(void) {
    unsigned long long v;
    static uint64_t s;
    USES(v);
    parameter(1);
    on_stack(1, 2, 3, 4, 5, 6, 7, 1);
    USES(g_open);
    USES(g_static);
    USES(s);
    /* a signed variable stays signed next to an unsigned operand */
    long long n = -7;
    v = TOP;
    printf("%llu %lld ", v / 3, (n--) / 2);
    printf("%d ", (++n) < 0);
    printf("%d\n", (n++) > 0);
    v = TOP;
    printf("%.0f ", as_double(v++));
    double sum = 0;
    sum += v--;
    printf("%.0f %.0f\n", sum, returned(v));
    size_t left = 3;
    int turns = 0;
    while (left-- > 0) turns++;
    printf("%d %d\n", turns, left == (size_t)-1);
    turns = 0;
    for (size_t i = 3; --i < 3; )
        if (++turns > 5) break;
    printf("%d\n", turns);
    return 0;
}
