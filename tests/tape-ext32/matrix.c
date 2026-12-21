/* Semantic matrix for 32-bit extension (tools/check-tape-ext32.cx): int and unsigned values at the 32-bit
 * edges, in registers and loaded from memory (locals, globals, near and far struct members, array elements
 * at positive and negative offsets), widened to 64 bits and then compared, divided and shifted signed and
 * unsigned.  The output must equal the C reference's. */
#include <stdio.h>
#include <limits.h>
struct far { char pad[20000]; int i; unsigned u; char pad2[8]; int j; };
static struct far g;
static int gi[8];
static unsigned gu[8];
static unsigned long acc;
static void mix(long long v) { acc = acc * 1000003u + (unsigned long long)v; }
static long long wide_i(int x) { return x; }
static unsigned long long wide_u(unsigned x) { return x; }
static int id(int x) { return x; }
static void use(int x, unsigned u) {
    long long a = x, b = u;
    mix(a); mix(b);
    mix(a < 0); mix(b < 0); mix(a / 3); mix(b / 3); mix(a % 7); mix((long long)(b % 7));
    mix(a >> 1); mix((long long)((unsigned long long)b >> 1)); mix(a == (long long)b); mix(a < (long long)b);
    mix(wide_i(x) + 1); mix((long long)wide_u(u) - 1);
    mix((long long)x * 3); mix((long long)u * 3);
}
int main(void) {
    static const int iv[] = {INT_MIN, -1, 0, 1, INT_MAX, INT_MIN + 1, -2};
    static const unsigned uv[] = {0x80000000u, 0xffffffffu, 0, 1, 0x7fffffffu, 0xfffffffeu, 2};
    int loc[4];
    unsigned uloc[4];
    for (int k = 0; k < 7; k++) {
        int x = iv[k];
        unsigned u = uv[k];
        use(x, u);
        loc[k & 3] = x; uloc[k & 3] = u;
        use(loc[k & 3], uloc[k & 3]);
        gi[k] = x; gu[k] = u;
        use(gi[k], gu[k]);
        int *p = &gi[k + 1];
        unsigned *q = &gu[k + 1];
        use(p[-1], q[-1]);
        g.i = x; g.u = u; g.j = id(x);
        use(g.i, g.u);
        use(g.j, (unsigned)g.j);
        struct far *gp = &g;
        use(gp->i, gp->u);
        long long s = (long long)x + (long long)g.i;
        unsigned long long t = (unsigned long long)u + g.u;
        mix(s); mix((long long)t);
        mix((long long)(x + 1)); mix((long long)(u + 1u));
        mix(x < 0 ? -(long long)x : x);
        mix((int)u < 0); mix((unsigned)x > 0x7fffffffu);
    }
    printf("%lu\n", acc);
    return 0;
}
