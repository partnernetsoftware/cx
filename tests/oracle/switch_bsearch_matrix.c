/* Comprehensive switch binary-search dispatch matrix:
 * dense, sparse, negative/INT_MIN/INT_MAX/LLONG_MIN/LLONG_MAX/ULLONG_MAX,
 * unsigned/char/short/long scrutinee, fallthrough, nested switch,
 * Duff's device, middle default, goto into case, 0/1/2/3/4 cases. */
#include <stdio.h>
#include <limits.h>

static int sw_dense(int x) {
    switch (x) {
        case 0: return 100; case 1: return 101; case 2: return 102; case 3: return 103;
        case 4: return 104; case 5: return 105; case 6: return 106; case 7: return 107;
        case 8: return 108; case 9: return 109; case 10: return 110; case 11: return 111;
        case 12: return 112; case 13: return 113; case 14: return 114; case 15: return 115;
        default: return -1;
    }
}

static int sw_sparse_neg(int x) {
    switch (x) {
        case 1000000: return 5;
        case INT_MIN: return 1;
        case -42: return 2;
        case 0: return 3;
        case 42: return 4;
        case INT_MAX: return 6;
        default: return 99;
    }
}

static int sw_llong(long long x) {
    switch (x) {
        case LLONG_MIN: return 11;
        case -1000000000000LL: return 12;
        case -1LL: return 13;
        case 0LL: return 14;
        case 1000000000000LL: return 15;
        case LLONG_MAX: return 16;
        default: return 17;
    }
}

static int sw_ullong(unsigned long long x) {
    switch (x) {
        case 0ULL: return 21;
        case 1ULL: return 22;
        case 0x7fffffffULL: return 23;
        case 0x80000000ULL: return 24;
        case 0x7fffffffffffffffULL: return 25;
        case 0x8000000000000000ULL: return 26;
        case ULLONG_MAX: return 27;
        default: return 28;
    }
}

static int sw_uchar(unsigned char c) {
    switch (c) {
        case 0: return 1;
        case 127: return 2;
        case 128: return 3;
        case 200: return 4;
        case 255: return 5;
        default: return 0;
    }
}

static int sw_fallthrough_mid_default(int x) {
    int acc = 0;
    switch (x) {
        case 10: acc += 1;
        case 2: acc += 2; break;
        default: acc += 100;
        case 5: acc += 5;
        case 1: acc += 10; break;
        case 8: acc += 8; break;
    }
    return acc;
}

static int sw_nested(int a, int b) {
    switch (a) {
        case 1:
        case 2:
        case 3:
        case 4:
            switch (b) {
                case 10: return a * 10 + 1;
                case 20: return a * 10 + 2;
                case 30: return a * 10 + 3;
                case 40: return a * 10 + 4;
                default: return a * 10 + 9;
            }
        case 5: return 55;
        default: return -9;
    }
}

static int sw_duff(int count) {
    int sum = 0;
    int n = (count + 7) / 8;
    switch (count % 8) {
        case 0: do { sum += 1;
        case 7:      sum += 1;
        case 6:      sum += 1;
        case 5:      sum += 1;
        case 4:      sum += 1;
        case 3:      sum += 1;
        case 2:      sum += 1;
        case 1:      sum += 1;
                } while (--n > 0);
    }
    return sum;
}

static int sw_goto_case(int x, int jump_in) {
    int r = 0;
    if (jump_in) goto inside;
    switch (x) {
        case 1: r = 10; break;
        case 2: r = 20; break;
        case 3:
        inside:
            r += 30; break;
        case 4: r = 40; break;
        default: r = 50; break;
    }
    return r;
}

static int sw_small_and_types(int n, short sh, long lg, int *calls) {
    int r = 0;
    switch (n) { }
    switch (n) { case 1: r += 1; break; }
    switch (n) { case 1: r += 2; break; case 2: r += 4; break; }
    switch (n) { case 3: r += 8; break; case 1: r += 16; break; case 2: r += 32; break; }
    switch (n) { case 4: r += 64; break; case 2: r += 128; break; case 1: r += 256; break; case 3: r += 512; break; }
    switch (sh) { case -32768: r += 1000; break; case -1: r += 2000; break; case 0: r += 3000; break; case 32767: r += 4000; break; }
    switch (lg) { case -100000L: r += 10; break; case 0L: r += 20; break; case 100000L: r += 30; break; case 200000L: r += 40; break; }
    switch ((*calls)++, n) { case 1: r += 1; break; case 2: r += 2; break; case 3: r += 3; break; case 4: r += 4; break; default: r += 5; break; }
    return r;
}

int main(void) {
    unsigned h = 0;
    for (int i = -1; i <= 16; i++) h = h * 31u + (unsigned)sw_dense(i);
    printf("dense=%u\n", h);
    printf("sparse=%d,%d,%d,%d,%d,%d,%d\n",
           sw_sparse_neg(INT_MIN), sw_sparse_neg(-42), sw_sparse_neg(0),
           sw_sparse_neg(42), sw_sparse_neg(1000000), sw_sparse_neg(INT_MAX), sw_sparse_neg(7));
    printf("llong=%d,%d,%d,%d,%d,%d,%d\n",
           sw_llong(LLONG_MIN), sw_llong(-1000000000000LL), sw_llong(-1LL),
           sw_llong(0LL), sw_llong(1000000000000LL), sw_llong(LLONG_MAX), sw_llong(99LL));
    printf("ullong=%d,%d,%d,%d,%d,%d,%d,%d\n",
           sw_ullong(0ULL), sw_ullong(1ULL), sw_ullong(0x7fffffffULL), sw_ullong(0x80000000ULL),
           sw_ullong(0x7fffffffffffffffULL), sw_ullong(0x8000000000000000ULL),
           sw_ullong(ULLONG_MAX), sw_ullong(42ULL));
    printf("uchar=%d,%d,%d,%d,%d,%d\n",
           sw_uchar(0), sw_uchar(127), sw_uchar(128), sw_uchar(200), sw_uchar(255), sw_uchar(50));
    printf("fall=%d,%d,%d,%d,%d,%d\n",
           sw_fallthrough_mid_default(10), sw_fallthrough_mid_default(2),
           sw_fallthrough_mid_default(99), sw_fallthrough_mid_default(5),
           sw_fallthrough_mid_default(1), sw_fallthrough_mid_default(8));
    printf("nest=%d,%d,%d,%d\n",
           sw_nested(1, 10), sw_nested(3, 40), sw_nested(4, 99), sw_nested(5, 10));
    printf("duff=%d,%d,%d\n", sw_duff(1), sw_duff(8), sw_duff(23));
    printf("goto=%d,%d,%d\n", sw_goto_case(2, 0), sw_goto_case(99, 1), sw_goto_case(99, 0));
    int calls = 0;
    int s0 = sw_small_and_types(99, 7, 7L, &calls);
    int s1 = sw_small_and_types(1, -32768, -100000L, &calls);
    int s2 = sw_small_and_types(4, 32767, 200000L, &calls);
    printf("small=%d,%d,%d,calls=%d\n", s0, s1, s2, calls);
    return 0;
}
