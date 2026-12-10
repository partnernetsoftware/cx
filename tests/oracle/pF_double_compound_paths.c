#include <stdio.h>

static double dg = 10.0;
static float fg = 4.0f;
struct Amount { double d; float f; };
static void adjust(double *d, float *f, struct Amount *p) {
    *d += 3;
    *f -= 2.0f;
    p->d *= 2.0;
    p->f /= 2;
}
int main(void) {
    double d = 1.5, da[2];
    float f = 4.0f, fa[2];
    struct Amount a;
    d += 0.25;
    f -= 2;
    dg /= 2;
    fg *= 3.0f;
    da[0] = 3.5; da[1] = 8.0;
    fa[0] = 2.0f; fa[1] = 6.0f;
    int i = 0;
    double da_result = (da[i++] += 2);
    fa[i] -= 0.5f;
    a.d = 2.0; a.f = 8.0f;
    a.d += 1; a.f *= 0.5f;
    adjust(&d, &f, &a);
    printf("local=%.2f,%.2f global=%.2f,%.2f\n", d, f, dg, fg);
    printf("index=%d array=%.2f,%.2f,%.2f return=%.2f\n", i, da[0], da[1], fa[1], da_result);
    printf("member=%.2f,%.2f\n", a.d, a.f);
    return 0;
}
