/* Results are specified by CX, not by the host C compiler on overflow. */
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/* name, source, signed 32, unsigned 32, signed 64, unsigned 64 */
#define COMMON(X, cast, suffix) \
    X(nan_pos, (cast)NAN, 0, 0, 0, 0) \
    X(nan_neg, -(cast)NAN, 0, 0, 0, 0) \
    X(inf_pos, (cast)INFINITY, INT_MAX, UINT_MAX, LLONG_MAX, ULLONG_MAX) \
    X(inf_neg, -(cast)INFINITY, INT_MIN, 0, LLONG_MIN, 0) \
    X(zero_pos, (cast)0.0, 0, 0, 0, 0) \
    X(zero_neg, -(cast)0.0, 0, 0, 0, 0) \
    X(below_zero, -(cast)0.875, 0, 0, 0, 0) \
    X(below_one, -(cast)1.875, -1, 0, -1, 0) \
    X(negative, -(cast)73.875, -73, 0, -73, 0) \
    X(positive, (cast)73.875, 73, 73, 73, 73) \
    X(exact_i32, 0x1p31##suffix, INT_MAX, 0x80000000u, 0x80000000LL, 0x80000000ULL) \
    X(exact_n32, -0x1p31##suffix, INT_MIN, 0, -0x80000000LL, 0) \
    X(exact_u32, 0x1p32##suffix, INT_MAX, UINT_MAX, 0x100000000LL, 0x100000000ULL) \
    X(exact_i64, 0x1p63##suffix, INT_MAX, UINT_MAX, LLONG_MAX, 0x8000000000000000ULL) \
    X(exact_n64, -0x1p63##suffix, INT_MIN, 0, LLONG_MIN, 0) \
    X(exact_u64, 0x1p64##suffix, INT_MAX, UINT_MAX, LLONG_MAX, ULLONG_MAX)

#define DOUBLE_CASES(X) \
    COMMON(X, double, ) \
    X(d_i32_below, 0x1.fffffffffffffp30, INT_MAX, 0x7fffffffu, 0x7fffffffLL, 0x7fffffffULL) \
    X(d_i32_above, 0x1.0000000200000p31, INT_MAX, 0x80000001u, 0x80000001LL, 0x80000001ULL) \
    X(d_n32_inside, -0x1.fffffffc00000p30, INT_MIN + 1, 0, -0x7fffffffLL, 0) \
    X(d_n32_outside, -0x1.0000000200000p31, INT_MIN, 0, -0x80000001LL, 0) \
    X(d_u32_below, 0x1.fffffffffffffp31, INT_MAX, UINT_MAX, 0xffffffffLL, 0xffffffffULL) \
    X(d_u32_above, 0x1.0000000100000p32, INT_MAX, UINT_MAX, 0x100000001LL, 0x100000001ULL) \
    X(d_i64_below, 0x1.fffffffffffffp62, INT_MAX, UINT_MAX, LLONG_MAX - 1023, 0x7ffffffffffffc00ULL) \
    X(d_i64_above, 0x1.0000000000001p63, INT_MAX, UINT_MAX, LLONG_MAX, 0x8000000000000800ULL) \
    X(d_n64_inside, -0x1.fffffffffffffp62, INT_MIN, 0, LLONG_MIN + 1024, 0) \
    X(d_n64_outside, -0x1.0000000000001p63, INT_MIN, 0, LLONG_MIN, 0) \
    X(d_u64_below, 0x1.fffffffffffffp63, INT_MAX, UINT_MAX, LLONG_MAX, ULLONG_MAX - 2047) \
    X(d_u64_above, 0x1.0000000000001p64, INT_MAX, UINT_MAX, LLONG_MAX, ULLONG_MAX)

#define FLOAT_CASES(X) \
    COMMON(X, float, f) \
    X(f_i32_below, 0x1.fffffep30f, INT_MAX - 127, 0x7fffff80u, 0x7fffff80LL, 0x7fffff80ULL) \
    X(f_i32_above, 0x1.000002p31f, INT_MAX, 0x80000100u, 0x80000100LL, 0x80000100ULL) \
    X(f_n32_inside, -0x1.fffffep30f, INT_MIN + 128, 0, -0x7fffff80LL, 0) \
    X(f_n32_outside, -0x1.000002p31f, INT_MIN, 0, -0x80000100LL, 0) \
    X(f_u32_below, 0x1.fffffep31f, INT_MAX, UINT_MAX - 255, 0xffffff00LL, 0xffffff00ULL) \
    X(f_u32_above, 0x1.000002p32f, INT_MAX, UINT_MAX, 0x100000200LL, 0x100000200ULL) \
    X(f_i64_below, 0x1.fffffep62f, INT_MAX, UINT_MAX, 0x7fffff8000000000LL, 0x7fffff8000000000ULL) \
    X(f_i64_above, 0x1.000002p63f, INT_MAX, UINT_MAX, LLONG_MAX, 0x8000010000000000ULL) \
    X(f_n64_inside, -0x1.fffffep62f, INT_MIN, 0, -0x7fffff8000000000LL, 0) \
    X(f_n64_outside, -0x1.000002p63f, INT_MIN, 0, LLONG_MIN, 0) \
    X(f_u64_below, 0x1.fffffep63f, INT_MAX, UINT_MAX, LLONG_MAX, 0xffffff0000000000ULL) \
    X(f_u64_above, 0x1.000002p64f, INT_MAX, UINT_MAX, LLONG_MAX, ULLONG_MAX)

struct converted { int i; unsigned int u; long long l; unsigned long long ul; };
#define GLOBALS(name, x, i, u, l, ul) \
    static struct converted name##_global = {(int)(x), (x), (long long)(x), (x)};
#define DOUBLE_GLOBALS(name, x, i, u, l, ul) GLOBALS(d_##name, x, i, u, l, ul)
#define FLOAT_GLOBALS(name, x, i, u, l, ul) GLOBALS(f_##name, x, i, u, l, ul)
/* Use a second expansion layer so token pasting makes unique names for common rows. */
DOUBLE_CASES(DOUBLE_GLOBALS)
FLOAT_CASES(FLOAT_GLOBALS)

#define CHECK(test, name, path) do { \
    if (!(test)) { puts("fp-saturate FAIL " #name " " path); return 1; } \
} while (0)

#define RUN(T, name, x, ei, eu, el, eul) do { \
    if (mode == 0 || mode == 3) { \
        CHECK(name##_global.i == (ei) && name##_global.u == (eu), name, "global32"); \
        CHECK(name##_global.l == (el) && name##_global.ul == (eul), name, "global64"); \
    } \
    volatile T source = (x); \
    if (mode == 0 || mode == 1) { \
        unsigned int u = source; \
        CHECK((int)source == (ei) && u == (eu), name, "runtime32"); \
    } \
    if (mode == 0 || mode == 2) { \
        unsigned long long u = source; \
        CHECK((long long)source == (el) && u == (eul), name, "runtime64"); \
    } \
} while (0);
#define DOUBLE_RUN(name, x, i, u, l, ul) RUN(double, d_##name, x, i, u, l, ul)
#define FLOAT_RUN(name, x, i, u, l, ul) RUN(float, f_##name, x, i, u, l, ul)

int main(int argc, char **argv) {
    int mode = 0;
    if (argc == 2 && !strcmp(argv[1], "32")) mode = 1;
    else if (argc == 2 && !strcmp(argv[1], "64")) mode = 2;
    else if (argc == 2 && !strcmp(argv[1], "constant")) mode = 3;
    else if (argc != 1) return 2;
    DOUBLE_CASES(DOUBLE_RUN)
    FLOAT_CASES(FLOAT_RUN)
    puts("fp-saturate PASS");
    return 0;
}
