/* Global pointers with qualified pointees, floating and integer operands in one compound assignment, and every kind of
   object a float pointer can point at. */
#include "gptr_base.h"
typedef float F;
typedef struct { char c; F f; double d; F a[3]; } R;
static volatile float *vf; static volatile int *vi; static const float *cf; static const double *cd; static const int *ci;
static volatile unsigned char *vc; static float *restrict rf; static float *const kf = 0;
static float *pf; static double *pd; static int *pi; static unsigned char *pc; static long *pl; static unsigned *pu;
static float fs[4]; static double ds[4]; static int is[4]; static unsigned char cs[4]; static long ls[4]; static unsigned us[4];
static F *g; static double *h; static F *sg; extern F *eg; F *eg;
static F gs = 1.25f, ga[3] = {1.5f, 2.5f, 3.5f}, g2[2][2], ss, *init = &gs, *init2 = ga + 1; static double dd = 1.5, da[3], *hinit = da;
static R gr, *pr;
static void set(F *p) { g = p; }
static void bump(void) { g[0] += 1.5f; *g *= 2; g[0]++; ++*g; }
static double sum(const F *p, int n) { double s = 0; for (int i = 0; i < n; i++) s += p[i]; return s; }
static void fill(void) { for (int j = 0; j < 4; j++) { fs[j] = j + 1.25f; ds[j] = j + 2.75; is[j] = 10 * j - 5; cs[j] = 250 + j; ls[j] = -3 * j; us[j] = 7u * j; } }
#define MIX(e) { fill(); pf = fs + 1; pd = ds + 1; pi = is + 1; pc = cs + 1; pl = ls + 1; pu = us + 1; double x = (double)(e); \
    printf("%s = %.9g | %.9g %.17g %d %d %ld %u\n", #e, x, fs[1], ds[1], is[1], cs[1], ls[1], us[1]); }
static void mixed(void) {
    MIX(*pf += 3) MIX(*pf += *pi) MIX(pf[0] -= *pc) MIX(*(pf) *= *pd) MIX((*pf) /= 3) MIX(*pf += *pl) MIX(*pf *= *pu)
    MIX(*pd += 3) MIX(*pd += *pi) MIX(pd[0] -= *pf) MIX(*(pd) *= *pc) MIX((*pd) /= *pi) MIX(*pd -= *pl)
    MIX(*pi += 1.5) MIX(*pi *= *pf) MIX(pi[0] -= *pd) MIX(*(pi) /= .5f) MIX(*pi += *pc)
    MIX(*pc -= 1.5) MIX(*pc += *pi) MIX(*pc /= 2.5f) MIX(*pl += 2.5) MIX(*pl *= *pd) MIX(*pu += 1.75f) MIX(*pu -= *pc)
    MIX((*pf)++) MIX(++(*pf)) MIX((*pf)--) MIX(--(*pf)) MIX(pf[1]++) MIX(--pf[1]) MIX((*pd)++) MIX(++(*pd)) MIX((*pd)--) MIX(--(*pd))
    MIX((*pi)++) MIX(++(*pi)) MIX((*pc)++) MIX(++pc[0]) MIX((*pc)--) MIX((*pl)--) MIX((*pu)++) MIX(*pf = *pi) MIX(*pi = *pd) MIX(*pf = *pd)
}
int main(void) {
    fill(); mixed(); fill();
    vf = fs; vi = is; vc = cs; cf = fs; cd = ds; ci = is; rf = fs + 2;
    *vf += 2; (*vf)++; *(vf + 1) *= 3; vf[2] = *(vf); --vf[3]; *vi |= 6; *(vi + 1) <<= 2; ++*vi; vi[2]--; *(vc) ^= 255; (*(vc + 1))++;
    printf("%g %g %g %g | %d %d %d | %d %d | %g %g %d %d\n", cf[0], *(cf + 1), *cf, (cf)[3], ci[0], *(ci + 1), ci[2], vc[0], vc[1], *cd, *(cd + 1), ci[3], kf == 0);
    printf("%d\n", *ci++); printf("%d\n", *++ci);
    *rf += .5f; rf++; *rf -= .5f; printf("%g %g\n", fs[2], fs[3]);
    F lo = 3.5f, la[3] = {1, 2, 3}; static F st = 4.5f; double ld = 7.25;
    g = &gs; bump(); printf("%g\n", gs); g = &ss; bump(); printf("%g\n", ss); g = &lo; bump(); printf("%g\n", lo);
    g = &st; bump(); printf("%g\n", st); g = la + 1; bump(); printf("%g %g %g\n", la[0], la[1], la[2]);
    pr = &gr; g = &gr.f; bump(); printf("%g %g %d\n", gr.f, gr.d, gr.c); g = &pr->a[1]; bump(); printf("%g %g %g %g\n", gr.a[0], gr.a[1], gr.a[2], gr.d);
    g = g2[1]; bump(); g[1] = 9; printf("%g %g %g\n", g2[0][1], g2[1][0], g2[1][1]);
    g = malloc(3 * sizeof *g); g[0] = 1.1f; g[1] = g[0] * 2; g[2] = -g[1]; printf("%.9g %.9g %.9g %d\n", g[0], g[1], g[2], (int)sizeof *g);
    F bits = 1.1f; printf("%d\n", memcmp(g, &bits, sizeof bits)); free(g);
    set(ga); g[2] -= .25; printf("%g %g\n", ga[2], sum(g, 3)); *init += 1; init2[1] = 8; printf("%g %g\n", gs, ga[2]);
    h = &dd; *h += .5; h[0] *= 3; printf("%g\n", dd); h = &ld; (*h)--; printf("%g\n", ld); h = &gr.d; *h = 2.75; printf("%g %g\n", gr.d, gr.a[0]);
    hinit[2] = 1e300; *hinit++ = -1; printf("%g %g %g\n", da[0], da[2], *hinit);
    sg = eg = &gs; *sg = 16777217; printf("%.9g %d\n", *eg, *sg == 16777216.0f); sg[0] = (F)0.1; printf("%.17g %d\n", (double)*sg, *sg == 0.1);
    return 0;
}
