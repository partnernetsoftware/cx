// covers: C99-6.5.16.2 6.3.1.4 6.3.1.8
#include <stdio.h>

static signed char gs = -7;
unsigned short gu = 11;
unsigned int ua[2] = {19, 23};
long gl = -35L;
unsigned long long gul = 0x8000000000000000ULL;
double gd = 3.0;
struct Fields { short s; unsigned char u; float f; int bits : 6; };

int main(void) {
    struct Fields m = {-11, 13, 3.0f, -9};
    struct Fields *p = &m;
    static unsigned long saved = 41;
    signed char cs = -17;
    unsigned char cu = 17;
    short ss = -21;
    unsigned short su = 21;
    int si = -31;
    unsigned int ui = 31;
    long sl = -41;
    unsigned long ul = 43;
    float frac = 0.5f;
    double two = 2.0;
    int a = (cs *= frac), b = (cu += two), c = (ss -= frac), d = (su /= two);
    printf("%d %d %d %d / %d %d %d %d\n", a, b, c, d, cs, cu, ss, su);
    a = (si /= two); b = (ui *= frac); c = (sl += frac); d = (ul -= 1.5);
    printf("%d %d %d %d / %d %u %ld %lu\n", a, b, c, d, si, ui, sl, ul);

    int index = 0;
    unsigned int e = (ua[index++] *= frac);
    signed char *sp = &gs;
    short *mp = &m.s;
    printf("%u %d %u %u\n", e, index, ua[0], ua[1]);
    a = (*sp += 1.75); b = (gu *= frac); c = (*mp /= two); d = (p->u -= 1.75f);
    printf("%d %d %d %d / %d %u %d %u\n", a, b, c, d, gs, (unsigned)gu, m.s, (unsigned)m.u);
    long lr = (gl -= frac);
    unsigned long ur = (saved *= 0.5);
    unsigned long long high = (gul += two);
    printf("%ld %lu %d %d\n", lr, ur, high == 0x8000000000000000ULL, gul == high);
    int bf = (p->bits *= frac);
    printf("%d %d\n", bf, m.bits);

    float fa[2] = {3.0f, 5.0f};
    static double df = -2.25;
    double *dp = &df;
    float ff = 3.0f;
    index = 0;
    a = ((fa[index++] += (unsigned char)2) == 5.0f);
    b = ((p->f *= (short)-3) == -9.0f);
    c = ((*dp -= 2U) == -4.25);
    d = ((gd /= 2UL) == 1.5);
    printf("%d %d %d %d %d / %d%d%d%d\n", a, b, c, d, index,
           fa[0] == 5.0f, m.f == -9.0f, df == -4.25, gd == 1.5);
    printf("%d %d\n", (ff += 16777216) == 16777220.0f, fa[1] == 5.0f);
    return 0;
}
