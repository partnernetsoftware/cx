#include <stdio.h>

#define TRUTH(x, result) do {                    \
    result = !(x);                              \
    result += 2 * !!(x);                        \
    result += 4 * (_Bool)(x);                   \
    if (x) result += 8;                         \
    while (x) { result += 16; break; }          \
    for (; (x);) { result += 32; break; }       \
    result += (x) ? 64 : 0;                     \
    result += 128 * ((x) && 1);                 \
    result += 256 * ((x) || 0);                 \
    { int iter = 0; do { if (++iter == 2) { result += 512; break; } } while (x); } \
    result += 1024 * (1 && (x));                 \
    result += 2048 * (0 || (x));                 \
} while (0)

struct Values { float f; double d; };
static float gf;
static double gd;

static void probe(float in_f, double in_d) {
    float f = in_f;
    double d = in_d;
    static float sf;
    static double sd;
    struct Values member = {in_f, in_d};
    float af[2] = {1.0f, in_f};
    double ad[2] = {1.0, in_d};
    float *pf = &f;
    double *pd = &d;
    int r, s;
    gf = f; gd = d; sf = f; sd = d;
    TRUTH(f, r); TRUTH(d, s); printf("local %d %d\n", r, s);
    TRUTH(gf, r); TRUTH(gd, s); printf("global %d %d\n", r, s);
    TRUTH(sf, r); TRUTH(sd, s); printf("static %d %d\n", r, s);
    TRUTH(member.f, r); TRUTH(member.d, s); printf("member %d %d\n", r, s);
    TRUTH(*pf, r); TRUTH(*pd, s); printf("pointer %d %d\n", r, s);
    TRUTH(af[1], r); TRUTH(ad[1], s); printf("array %d %d\n", r, s);
}

int main(void) {
    probe(-0.0f, -0.0);
    probe(+0.0f, +0.0);
    probe(-1.0f, -1.0);
    probe(+1.0f, +1.0);
    return 0;
}
