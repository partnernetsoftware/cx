#include <stdio.h>
#include <limits.h>

int main(void) {
    /* 1. Mixed signed/unsigned & wider operands (ompcdx1 + cc #2) */
    unsigned int u = 99u;
    int o1 = __builtin_add_overflow(-1, 1, &u);
    printf("mix_add_m1_1_u=%d val=%u\n", o1, u);

    int si = 99;
    int o2 = __builtin_add_overflow(4294967296LL, 0, &si);
    printf("mix_add_4g_0_i=%d val=%d\n", o2, si);

    si = 99;
    int o3 = __builtin_mul_overflow(4294967296LL, 1, &si);
    printf("mix_mul_4g_1_i=%d val=%d\n", o3, si);

    si = 0;
    int o4 = __builtin_add_overflow(-1, 0u, &si);
    printf("mix_add_m1_0u_i=%d val=%d\n", o4, si);

    si = 0;
    int o5 = __builtin_sub_overflow(0u, 1u, &si);
    printf("mix_sub_0u_1u_i=%d val=%d\n", o5, si);

    si = 0;
    int o6 = __builtin_add_overflow(UINT_MAX, 0, &si);
    printf("mix_add_umax_0_i=%d val=%d\n", o6, si);

    u = 0u;
    int o7 = __builtin_mul_overflow(-1, 1u, &u);
    printf("mix_mul_m1_1u_u=%d val=%u\n", o7, u);

    /* 2. Result narrower than operands (cc #1) */
    signed char sc = 0;
    int o8 = __builtin_add_overflow(200, 100, &sc);
    printf("nar_sc=%d val=%d\n", o8, (int)sc);

    unsigned char uc = 0;
    int o9 = __builtin_add_overflow(200, 100, &uc);
    printf("nar_uc=%d val=%u\n", o9, (unsigned)uc);

    short sh = 0;
    int o10 = __builtin_mul_overflow(1000L, 100L, &sh);
    printf("nar_sh=%d val=%d\n", o10, (int)sh);

    /* 3. Result wider than operands (cc #3) */
    long long sl = 0;
    int o11 = __builtin_mul_overflow(INT_MAX, INT_MAX, &sl);
    printf("wide_mul=%d val=%lld\n", o11, sl);

    /* 4. Boundaries + wrap-around values (cc #4 & #6) */
    sl = 0;
    int o12 = __builtin_mul_overflow(LLONG_MIN, -1LL, &sl);
    printf("bnd_llmin_m1=%d val=%lld\n", o12, sl);

    si = 0;
    int o13 = __builtin_sub_overflow(0, INT_MIN, &si);
    printf("bnd_0_imin=%d val=%d\n", o13, si);

    sl = 0;
    int o14 = __builtin_mul_overflow(INT_MIN, -1, &sl);
    printf("bnd_imin_m1_ll=%d val=%lld\n", o14, sl);

    unsigned long long ul = 0;
    int o15 = __builtin_add_overflow(ULLONG_MAX, 1ULL, &ul);
    printf("bnd_ullmax=%d val=%llu\n", o15, ul);

    int o16 = __builtin_sub_overflow(0ULL, 1ULL, &ul);
    printf("bnd_u64_sub=%d val=%llu\n", o16, ul);

    int o17 = __builtin_mul_overflow(0x100000000ULL, 0x100000000ULL, &ul);
    printf("bnd_u64_mul=%d val=%llu\n", o17, ul);

    /* 5. Aliased operands + single evaluation side effects (cc #7) */
    int a = 100, b = 23, res = 0;
    int o18 = __builtin_add_overflow(a++, b++, &res);
    printf("side_fx=%d res=%d a=%d b=%d\n", o18, res, a, b);

    int al = 100;
    int o19 = __builtin_add_overflow(al, 23, &al);
    printf("alias_add=%d al=%d\n", o19, al);

    long long ml = 1000LL;
    int o20 = __builtin_mul_overflow(ml, ml, &ml);
    printf("alias_mul=%d ml=%lld\n", o20, ml);

    /* 6. Same-type 32/64-bit signed/unsigned boundaries */
    si = 0;
    int o21 = __builtin_add_overflow(INT_MAX, 1, &si);
    printf("s32_add_ov=%d val=%d\n", o21, si);
    int o22 = __builtin_add_overflow(INT_MAX - 5, 5, &si);
    printf("s32_add_ok=%d val=%d\n", o22, si);
    int o23 = __builtin_sub_overflow(INT_MIN, 1, &si);
    printf("s32_sub_ov=%d val=%d\n", o23, si);
    int o24 = __builtin_mul_overflow(50000, 50000, &si);
    printf("s32_mul_ov=%d val=%d\n", o24, si);
    int o25 = __builtin_mul_overflow(-30000, 30000, &si);
    printf("s32_mul_ok=%d val=%d\n", o25, si);

    u = 0u;
    int o26 = __builtin_add_overflow(UINT_MAX, 1u, &u);
    printf("u32_add_ov=%d val=%u\n", o26, u);
    int o27 = __builtin_sub_overflow(0u, 1u, &u);
    printf("u32_sub_ov=%d val=%u\n", o27, u);
    int o28 = __builtin_mul_overflow(65536u, 65536u, &u);
    printf("u32_mul_ov=%d val=%u\n", o28, u);

    sl = 0;
    int o29 = __builtin_add_overflow(LLONG_MAX, 1LL, &sl);
    printf("s64_add_ov=%d val=%lld\n", o29, sl);
    int o30 = __builtin_sub_overflow(LLONG_MIN, 1LL, &sl);
    printf("s64_sub_ov=%d val=%lld\n", o30, sl);
    int o31 = __builtin_mul_overflow(3037000500LL, 3037000500LL, &sl);
    printf("s64_mul_ov=%d\n", o31);
    int o32 = __builtin_mul_overflow(1000000LL, -2000000LL, &sl);
    printf("s64_mul_ok=%d val=%lld\n", o32, sl);
    return 0;
}
