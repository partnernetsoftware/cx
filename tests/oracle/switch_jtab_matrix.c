/* Dense jump-table (.jtab) regression matrix:
 * dense with holes, out-of-bounds (below/above), no-default dense switch,
 * negative dense range, high-bit unsigned dense range. */
#include <stdio.h>
#include <limits.h>

static int sw_holes(int x) {
    switch (x) {
        case 0: return 10; case 1: return 11; case 3: return 13; case 4: return 14;
        case 6: return 16; case 7: return 17; case 9: return 19; case 10: return 20;
        case 12: return 22; case 14: return 24;
        default: return -7;
    }
}

static int sw_no_default(int x) {
    int r = 500;
    switch (x) {
        case 100: r = 1; break; case 101: r = 2; break; case 102: r = 3; break; case 103: r = 4; break;
        case 104: r = 5; break; case 105: r = 6; break; case 106: r = 7; break; case 107: r = 8; break;
        case 109: r = 10; break;
    }
    return r;
}

static int sw_neg_dense(int x) {
    switch (x) {
        case -20: return 1; case -19: return 2; case -18: return 3; case -17: return 4;
        case -16: return 5; case -15: return 6; case -13: return 8; case -12: return 9;
        case -11: return 10;
        default: return 0;
    }
}

static int sw_high_unsigned(unsigned long long x) {
    switch (x) {
        case 0xfffffffffffffff0ULL: return 1; case 0xfffffffffffffff1ULL: return 2;
        case 0xfffffffffffffff2ULL: return 3; case 0xfffffffffffffff4ULL: return 5;
        case 0xfffffffffffffff5ULL: return 6; case 0xfffffffffffffff6ULL: return 7;
        case 0xfffffffffffffff8ULL: return 9; case 0xfffffffffffffff9ULL: return 10;
        case 0xffffffffffffffffULL: return 16;
        default: return 99;
    }
}

int main(void) {
    unsigned h = 0;
    for (int i = -2; i <= 17; i++) h = h * 31u + (unsigned)(sw_holes(i) + 100);
    for (int i = 98; i <= 112; i++) h = h * 31u + (unsigned)sw_no_default(i);
    for (int i = -23; i <= -8; i++) h = h * 31u + (unsigned)sw_neg_dense(i);
    unsigned long long base = 0xffffffffffffffedULL;
    for (unsigned long long k = 0; k < 20; k++) h = h * 31u + (unsigned)sw_high_unsigned(base + k);
    h = h * 31u + (unsigned)sw_high_unsigned(0ULL);
    h = h * 31u + (unsigned)sw_holes(INT_MIN);
    h = h * 31u + (unsigned)sw_holes(INT_MAX);
    printf("jtab=%u\n", h);
    return 0;
}
