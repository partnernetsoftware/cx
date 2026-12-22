/* Full-family UB-free C99 regression test: for-loop init scalar declarations
 * (int, unsigned, short, unsigned char, float, double) must match regular local
 * declarations in width, signedness, implicit initializer conversion, and float32 storage. */
#include <stdio.h>

static unsigned f_tern(int c, long l, int y) {
    return (unsigned)(c ? l : y * 3);
}

static unsigned f_len(unsigned n, int a, int b) {
    return n ? n : (unsigned)(a - b);
}

int main(void) {
    for (int i = 1; i < 4; i++) {
        int s28 = i << 28;
        int lt0 = ((i - 2) < 0) ? 1 : 0;
        printf("%d %d %d %d\n", s28, lt0, (int)sizeof(i), (int)sizeof(i << 1));
    }
    unsigned long long wide_init = 0x100000005ULL;
    int n_uw = 0;
    for (unsigned int v = wide_init; n_uw < 1; n_uw++) {
        printf("uw %llu\n", (unsigned long long)v);
    }
    for (unsigned int u = 0; u < 3; u++) {
        unsigned long sh31 = (unsigned long)(u << 31);
        int cond31 = (u << 31) ? 1 : 0;
        unsigned long wrap = (unsigned long)(u - 1u);
        int lt1 = ((u - 1u) < 1u) ? 1 : 0;
        printf("%lx %d %lx %d %d\n", sh31, cond31, wrap, lt1, (int)sizeof(u));
    }
    for (unsigned int u = -8; u != (unsigned int)-7; u++) {
        printf("us %u\n", u >> 3);
    }
    for (unsigned int u = 2, k = 0; k < 4; u--, k++) {
        printf("ud %lld\n", (long long)u);
    }
    for (short s = 1; s < 3; s++) {
        printf("%d %d\n", (int)s, (int)sizeof(s));
    }
    for (unsigned char c = 1; c < 3; c++) {
        printf("%d %d\n", (int)c, (int)sizeof(c));
    }
    int n_fs = 0;
    for (float f = 3.0f; f > 0.0f && n_fs < 16; f -= 0.75f) {
        printf("fs %.2f\n", (double)f);
        n_fs++;
    }
    printf("fs_n %d\n", n_fs);
    int n_fm = 0;
    for (float f = 1.0f; f < 8.0f && n_fm < 16; f *= 2.0f) {
        printf("fm %.1f\n", (double)f);
        n_fm++;
    }
    printf("fm_n %d\n", n_fm);
    for (double d = 0.5; d < 2.0; d += 1.0) {
        printf("%.1f\n", d * 2.0);
    }
    unsigned imm_tr = (unsigned)0xc063480123456789ULL;
    int rx = -5;
    long rl = -3;
    unsigned ru = (unsigned)(sizeof(rx * 2) + rl + 1);
    printf("neg %x %u %u %u %u\n", imm_tr, f_tern(1, -3, -9), f_tern(0, -3, -9), f_len(0, 10, 3), ru);
    return (n_fs != 4 || n_fm != 3) ? 1 : 0;
}
