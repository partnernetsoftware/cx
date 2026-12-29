// covers: C99-7.12
/* The functions, macros and constants of <math.h> with one right answer: every result is compared by its bits. */
#include <math.h>
#include <stdio.h>
#include <string.h>


static double value(unsigned long u) { double d; memcpy(&d, &u, 8); return d; }
static float valuef(unsigned u) { float f; memcpy(&f, &u, 4); return f; }
/* the bits; a NaN counts as one value */
static unsigned long bits(double d) { unsigned long u; memcpy(&u, &d, 8); return d != d ? 0x7ff8000000000000UL : u; }
static unsigned bitsf(float f) { unsigned u; memcpy(&u, &f, 4); return f != f ? 0x7fc00000u : u; }

static float file_inf = INFINITY;
static float file_table[2] = {-HUGE_VALF, INFINITY};
static double file_double = INFINITY;

static unsigned long seed = 88172645463325252UL;
static unsigned long next(void) { seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17; return seed; }
static unsigned long sum;
static void add(unsigned long u) { sum = (sum ^ u) * 1099511628211UL; }

static int calls;
static double once(double x) { calls++; return x; }

/* C names the kinds and leaves their numbers open */
static int kind(int c) { return c == FP_NAN ? 0 : c == FP_INFINITE ? 1 : c == FP_ZERO ? 2 : c == FP_SUBNORMAL ? 3 : c == FP_NORMAL ? 4 : 5; }

static void one(double x, float f) {
    add(bits(nearbyint(x))); add(bitsf(nearbyintf(f)));
    if (fabs(x) < 9e18) { add((unsigned long)lrint(x)); add((unsigned long)llrint(x)); add((unsigned long)llround(x)); }
    if (fabsf(f) < 9e18f) { add((unsigned long)lrintf(f)); add((unsigned long)llrintf(f)); add((unsigned long)llroundf(f)); }
    add(bitsf(fabsf(f))); add(bitsf(ceilf(f))); add(bitsf(floorf(f))); add(bitsf(roundf(f))); add(bitsf(truncf(f)));
    add(bitsf(sqrtf(f)));
    add((unsigned long)(kind(fpclassify(x)) * 8 + kind(fpclassify(f))));
    add((unsigned long)(!!isnormal(x) * 2 + !!isnormal(f)));
}
static void two(double x, double y, float f, float g) {
    add(bits(fdim(x, y))); add(bitsf(fdimf(f, g)));
    if (f != 0.0f || g != 0.0f) { add(bitsf(fmaxf(f, g))); add(bitsf(fminf(f, g))); } /* C leaves the sign of the zero open */
    add(bitsf(copysignf(f, g))); add(bitsf(fmodf(f, g)));
    add((unsigned long)(!!isgreater(x, y) | !!isgreaterequal(x, y) << 1 | !!isless(x, y) << 2 | !!islessequal(x, y) << 3 |
                        !!islessgreater(x, y) << 4 | !!isunordered(x, y) << 5));
    add((unsigned long)(!!isgreater(f, g) | !!isgreaterequal(f, g) << 1 | !!isless(f, g) << 2 | !!islessequal(f, g) << 3 |
                        !!islessgreater(f, g) << 4 | !!isunordered(f, g) << 5));
}

int main(void) {
    static const unsigned long dv[] = {
        0, 1, 0x000fffffffffffffUL, 0x0010000000000000UL, 0x3fdfffffffffffffUL, 0x3fe0000000000000UL, 0x3fe0000000000001UL,
        0x3ff0000000000000UL, 0x3ff8000000000000UL, 0x4004000000000000UL, 0x400c000000000000UL, 0x432fffffffffffffUL,
        0x4330000000000001UL, 0x4340000000000001UL, 0x43d0000000000001UL, 0x7fefffffffffffffUL, 0x7ff0000000000000UL,
        0x7ff8000000000000UL};
    static const unsigned fv[] = {
        0, 1, 0x007fffffu, 0x00800000u, 0x3effffffu, 0x3f000000u, 0x3f000001u, 0x3f800000u, 0x3fc00000u, 0x40200000u,
        0x40600000u, 0x4affffffu, 0x4b000001u, 0x4b800001u, 0x5e800001u, 0x7f7fffffu, 0x7f800000u, 0x7fc00000u};
    float small = 1e-40f;
    enum { N = sizeof dv / sizeof dv[0] };
    printf("types %d %d %d %d %d %d\n", (int)sizeof(INFINITY), (int)sizeof(NAN), (int)sizeof(HUGE_VALF), (int)sizeof(HUGE_VAL), (int)sizeof(float_t), (int)sizeof(double_t));
    printf("file %08x %08x %08x %016lx\n", bitsf(file_inf), bitsf(file_table[0]), bitsf(file_table[1]), bits(file_double));
    printf("nan %f %f %d %d\n", nan(""), (double)nanf("1"), !!signbit(NAN), !!isnan(NAN));
    printf("kinds %d %d %d\n", FP_NAN != FP_INFINITE && FP_ZERO != FP_SUBNORMAL && FP_NORMAL != FP_ZERO,
           fpclassify(NAN) == FP_NAN && fpclassify(-INFINITY) == FP_INFINITE && fpclassify(-0.0) == FP_ZERO,
           fpclassify(small) == FP_SUBNORMAL && fpclassify((double)small) == FP_NORMAL && fpclassify(1e-310) == FP_SUBNORMAL);
    printf("flags %d %d\n", MATH_ERRNO, MATH_ERREXCEPT);
    for (int i = 0; i < N; i++) for (int s = 0; s < 2; s++) {
        double x = s ? -value(dv[i]) : value(dv[i]);
        float f = s ? -valuef(fv[i]) : valuef(fv[i]);
        sum = 0; one(x, f);
        printf("one %d%c %016lx %016lx %08x %08x %08x %08x %08x\n", i, "+-"[s], sum, bits(nearbyint(x)), bitsf(ceilf(f)),
               bitsf(floorf(f)), bitsf(roundf(f)), bitsf(truncf(f)), bitsf(sqrtf(f)));
        sum = 0;
        for (int j = 0; j < N; j++) { two(x, value(dv[j]), f, valuef(fv[j])); two(x, -value(dv[j]), f, -valuef(fv[j])); }
        printf("two %d%c %016lx %016lx %08x\n", i, "+-"[s], sum, bits(fdim(x, 1.0)), bitsf(fdimf(f, 1.0f)));
        sum = 0;
        for (int n = -320; n <= 320; n++) add(bitsf(ldexpf(f, n)));
        printf("ldexpf %d%c %016lx\n", i, "+-"[s], sum);
    }
    /* a macro evaluates each argument once */
    int r = isgreater(once(1), once(2)) + isgreaterequal(once(1), once(2)) + isless(once(1), once(2)) + islessequal(once(1), once(2)) +
            islessgreater(once(1), once(2)) + isunordered(once(1), once(2)) + (fpclassify(once(1)) == FP_NORMAL) + !!isnormal(once(1));
    printf("once %d %d\n", r, calls);
    sum = 0;
    for (int i = 1; i <= 100000; i++) {
        unsigned long r1 = next(), r2 = next(), r3 = next(), r4 = next(), r5 = next(), r6 = next(), r7 = next();
        double x = value(r1), y = value((r2 & 0x800fffffffffffffUL) | (1023 - 4 + r3 % 64) << 52);
        float f = valuef((unsigned)(r4 >> 32)), g = valuef(((unsigned)r5 & 0x807fffffu) | (unsigned)(127 - 4 + r6 % 32) << 23);
        if (f != f) f = valuef(0x7fc00000u); /* C says nothing about a signaling NaN */
        one(x, f); one(y, g); two(x, y, f, g); two(y, y, g, g);
        add(bitsf(ldexpf(g, (int)(r7 % 320) - 180)));
        if (i % 20000 == 0) printf("%d %016lx\n", i, sum);
    }
    return 0;
}
