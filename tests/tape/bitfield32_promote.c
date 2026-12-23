/* Regression test (BITFIELD-32): integer promotion of 31/32/33-bit bitfields across
 * unsigned long, unsigned long long, long, and unsigned declared types.
 * Verifies unary -/~, +/-/mul/<<, >>/==/?:, sizeof(-s.m)==4, widening store, assignment
 * expression value, and variadic passing match GCC/Clang/default backend on all 6 targets. */
#include <stdio.h>
#include <stdarg.h>

struct S {
    unsigned long m : 32;
    unsigned long k : 32;
};

struct T {
    unsigned long long a : 31;
    unsigned long long u : 32;
    unsigned long long b : 33;
    long c : 32;
    unsigned d : 32;
};

static unsigned int take_va_u32(int tag, ...) {
    va_list ap;
    va_start(ap, tag);
    unsigned int v = va_arg(ap, unsigned int);
    va_end(ap);
    return v + (unsigned int)tag;
}

int main(void) {
    struct S s = { 1, 4294967295u };
    struct T t = { 1, 1, 1, 1, 1 };
    struct S *p = &s;

    double d = -s.m;
    if (d != 4294967295.0) return 1;
    if (sizeof(-s.m) != 4 || sizeof(+s.m) != 4 || sizeof(-t.u) != 4 || sizeof(-t.c) != 4) return 2;
    if (sizeof(-t.a) != 4 || sizeof(-t.b) != 8 || sizeof(-t.d) != 4) return 3;
    if (((~s.m) >> 31) != 1) return 4;
    if (((s.m - 2) > 0xffffffffu) != 0) return 5;
    if (((s.k + 1) == 0) != 1) return 6;
    if ((((s.k << 4) >> 4) == s.k) != 0) return 7;
    if ((double)(p->k * p->k) != 1.0) return 8;
    if ((-s.m < 0) != 0) return 9;
    if ((-t.a < 0) != 1 || (-t.c < 0) != 1 || (-t.d > 0xffffffffu) != 0) return 10;
    if ((-t.b > 0xffffffffu) != 1) return 11;
    unsigned long z = s.k + 1;
    unsigned long q = (unsigned long)(0 ? 1 : s.k) + 1;
    if (z != 0 || q != 4294967296UL) return 12;
    if ((double)(-(s.m = 1)) != 4294967295.0) return 13;
    if (take_va_u32(1, -s.m) != 0u) return 14;
    if (sizeof((s.m = 1) + 0) != 4 || sizeof(++s.m + 0) != 4 || sizeof(s.m++ + 0) != 4 ||
        sizeof(--s.m + 0) != 4 || sizeof(s.m-- + 0) != 4) return 15;

    puts("TAPE_BITFIELD32 PASS cases=15");
    return 0;
}
