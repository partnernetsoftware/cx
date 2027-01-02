#include <math.h>
#include <stdio.h>
#include <string.h>

/* Narrow integers convert through signed int, then take the low bits.
 * Bool tests zero directly, including fractional values and NaNs. */
#define CONVERSIONS(X, T, prefix) \
    X(T, prefix##_outside_pos, (T)0x1.8p31, -1, 255, -1, 65535, 1) \
    X(T, prefix##_outside_neg, -(T)0x1.8p31, 0, 0, 0, 0, 1) \
    X(T, prefix##_wide_pos, (T)65793.875, 1, 1, 257, 257, 1) \
    X(T, prefix##_wide_neg, -(T)65793.875, -1, 255, -257, 65279, 1) \
    X(T, prefix##_frac_pos, (T)0.875, 0, 0, 0, 0, 1) \
    X(T, prefix##_frac_neg, -(T)0.875, 0, 0, 0, 0, 1) \
    X(T, prefix##_zero_pos, (T)0.0, 0, 0, 0, 0, 0) \
    X(T, prefix##_zero_neg, -(T)0.0, 0, 0, 0, 0, 0) \
    X(T, prefix##_nan_pos, (T)NAN, 0, 0, 0, 0, 1) \
    X(T, prefix##_nan_neg, -(T)NAN, 0, 0, 0, 0, 1) \
    X(T, prefix##_inf_pos, (T)INFINITY, -1, 255, -1, 65535, 1) \
    X(T, prefix##_inf_neg, -(T)INFINITY, 0, 0, 0, 0, 1)

struct converted { signed char c; unsigned char u; short s; unsigned short us; _Bool b; };
#define GLOBAL(T, name, x, c, u, s, us, b) \
    static struct converted name = {(signed char)(x), (x), (short)(x), (x), (x)};
CONVERSIONS(GLOBAL, double, d)
CONVERSIONS(GLOBAL, float, f)

#define CHECK(test, name, path) do { \
    if (!(test)) { puts("fp-narrow-bool FAIL " #name " " path); return 1; } \
} while (0)

#define RUN(T, name, x, ec, eu, es, eus, eb) do { \
    volatile T v = (x); \
    if (mode != 2) { \
        unsigned char u = v; unsigned short us = v; \
        CHECK(name.c == (ec) && name.u == (eu) && name.s == (es) && name.us == (eus), name, "global narrow"); \
        CHECK((signed char)v == (ec) && u == (eu) && (short)v == (es) && us == (eus), name, "runtime narrow"); \
    } \
    if (mode != 1) { \
        _Bool b = v; \
        CHECK(name.b == (eb), name, "global bool"); \
        CHECK((_Bool)v == (eb) && b == (eb), name, "runtime bool"); \
    } \
} while (0);

int main(int argc, char **argv) {
    int mode = 0;
    if (argc == 2 && !strcmp(argv[1], "narrow")) mode = 1;
    else if (argc == 2 && !strcmp(argv[1], "bool")) mode = 2;
    else if (argc != 1) return 2;
    CONVERSIONS(RUN, double, d)
    CONVERSIONS(RUN, float, f)
    puts("fp-narrow-bool PASS");
    return 0;
}
