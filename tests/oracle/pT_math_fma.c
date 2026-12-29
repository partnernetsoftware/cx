/* fma and fmaf round once. Every result is compared bit for bit with the host libm. */
#include <math.h>
#include <stdio.h>
#include <string.h>

static unsigned long state = 88172645463325252UL;
static unsigned long next(void) {
    state ^= state << 13; state ^= state >> 7; state ^= state << 17;
    return state * 2685821657736338717UL;
}
static unsigned long bits(double d) { unsigned long u; memcpy(&u, &d, 8); return d != d ? 0x7ff8000000000000UL : u; }
static double from(unsigned long u) { double d; memcpy(&d, &u, 8); return d; }
static unsigned bitsf(float f) { unsigned u; memcpy(&u, &f, 4); return f != f ? 0x7fc00000u : u; }
static float fromf(unsigned u) { float f; memcpy(&f, &u, 4); return f; }

static void d(const char *name, double x, double y, double z) {
    volatile double a = x, b = y, c = z;
    printf("%s %016lx\n", name, bits(fma(a, b, c)));
}
static void f(const char *name, float x, float y, float z) {
    volatile float a = x, b = y, c = z;
    printf("%s %08x\n", name, bitsf(fmaf(a, b, c)));
}

static double pick(void) {
    unsigned long u = next();
    switch (next() % 5) {
    case 0: return from(u);
    case 1: return from((u & 0x800fffffffffffffUL) | (963 + next() % 120) << 52);
    case 2: return from(u & 0x800fffffffffffffUL);
    case 3: return from((u & 0xfff0000000000000UL) | (next() & 7));
    default: return from((u & 0x800fffffe0000000UL) | (993 + next() % 60) << 52);
    }
}
static float pickf(void) {
    unsigned u = (unsigned)next();
    switch (next() % 4) {
    case 0: return fromf(u);
    case 1: return fromf((u & 0x807fffffu) | (unsigned)(107 + next() % 40) << 23);
    case 2: return fromf(u & 0x807fffffu);
    default: return fromf((u & 0xff800000u) | (unsigned)(next() & 3));
    }
}

int main(void) {
    double max = from(0x7fefffffffffffffUL), min = from(0x0010000000000000UL), tiny = from(1), inf = from(0x7ff0000000000000UL);
    d("max", max, 2, -max);
    d("wide", from(0x7e70000000000000UL), from(0x0170000000000000UL), 1);
    d("overflow", max, 2, 0);
    d("overflow-inf", max, 2, -inf);
    d("inf-zero", inf, 0, 1);
    d("inf-inf", inf, 1, -inf);
    d("cancel", 3, 5, -15);
    d("negative-zero", -0.0, 1, -0.0);
    d("tiny-zero", -tiny, 0.25, 0.0);
    d("tiny-half", tiny, 0.5, tiny);
    d("subnormal", min, 0.5, tiny);
    d("round-up-to-normal", from(0x000fffffffffffffUL), 1, tiny);
    d("tie", 1 + 0x1p-52, 1 + 0x1p-52, -1);
    d("tie-low", 1 + 0x1p-27, 1 + 0x1p-27, from(0x0000000000000001UL));
    d("tie-below", 1 + 0x1p-27, 1 + 0x1p-26, -tiny);
    d("tie-sticky-up", 1 + 0x1p-27, 1 + 0x1p-26, 0x1p-126);
    d("tie-sticky-even", 1 + 0x1p-27, 1 + 0x1p-26, 0);
    d("tie-sticky-down", 1 + 0x1p-27, 1 + 0x1.8p-26, -0x1p-126);
    f("f-odd", 1.5f, fromf(0x3f800001u), -0x1p-100f);
    f("f-even", 1.5f, fromf(0x3f800001u), 0x1p-100f);
    f("f-overflow", fromf(0x7f7fffffu), 2, -fromf(0x7f7fffffu));
    f("f-subnormal", fromf(1), 0.5f, fromf(1));
    f("f-inf", fromf(0x7f800000u), 1, -fromf(0x7f800000u));

    unsigned long sum = 0;
    for (int i = 0; i < 200000; i++) {
        double x = pick(), y = pick(), z = pick();
        if (i % 3 == 0) z = -x * y;
        if (i % 7 == 0) z = from(bits(-x * y) + next() % 5 - 2);
        float p = pickf(), q = pickf(), r = pickf();
        if (i % 3 == 0) r = -p * q;
        sum = sum * 1099511628211UL + bits(fma(x, y, z));
        sum = sum * 1099511628211UL + bitsf(fmaf(p, q, r));
        if (i % 20000 == 19999) printf("%d %016lx\n", i + 1, sum);
    }
    double (*fp)(double, double, double) = fma;
    float (*fpf)(float, float, float) = fmaf;
    printf("pointers %g %g\n", fp(2, 3, 4), (double)fpf(2, 3, 5));
    return 0;
}
