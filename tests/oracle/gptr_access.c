/* Reads and plain writes through global pointers, in the forms that name the pointer directly and in parentheses. */
#include "gptr_base.h"
#define SHOW(n, e) { x = 0; T *was = g = base; for (int j = 0; j < 4; j++) base[j] = (T)(j + 2.5); e; \
    printf("%s %s %g %d:", GP_STR(T), n, x, (int)(g - was)); for (int j = 0; j < 4; j++) printf(" %g", (double)base[j]); puts(""); }
#define ACCESS(n) static T base[4], *g, **gg = &g; static struct { char c; T v, *p; } rec, *rp; \
    static T first(const T *p) { return *p; } \
    static void GP_CAT(run_, n)(void) { double x; int i = 1; rp = &rec; rec.p = base; T local[2] = {(T)7.5, (T)8.5}; \
    SHOW("r1", x = g[i]) SHOW("r2", x = (g)[i]) SHOW("r3", x = *g) SHOW("r4", x = *(g)) SHOW("r5", x = *(g + 1)) \
    SHOW("r6", x = *g++) SHOW("r7", x = *(g++)) SHOW("r8", x = *++g) SHOW("r9", x = (*g)) SHOW("r10", x = (g + 1)[1]) \
    SHOW("r11", x = *(1 + g)) SHOW("r12", x = -*g) SHOW("r13", x = *g + *(g + 1)) SHOW("r14", x = *&g[1]) \
    SHOW("r15", x = (*gg)[1]) SHOW("r16", x = g[1] < g[2]) SHOW("r17", x = *g ? 5 : 6) SHOW("r18", x = first(g + 1)) \
    SHOW("r19", x = !*(g)) SHOW("r20", x = g[2] - g[1] * 2) SHOW("r21", ++g; x = *--g) SHOW("r22", x = (int)g[1]) \
    SHOW("w1", g[i] = 9.5) SHOW("w2", *g = 9.5) SHOW("w3", *(g) = 9.5) SHOW("w4", *(g + 1) = 9.5) SHOW("w5", (*g) = 9.5) \
    SHOW("w6", *g++ = 9.5) SHOW("w7", *(g++) = 9.5) SHOW("w8", *(g += 1) = 9.5) SHOW("w9", x = g[0] = g[1] = 6) \
    SHOW("w10", *g = g[3]) SHOW("w11", g[1] = i) SHOW("w12", (*gg)[1] += 1.5) SHOW("w13", **gg += 1.5) SHOW("w14", gg[0][1]++) \
    SHOW("w15", rec.p[1] += 1.5) SHOW("w16", *rec.p += 1.5) SHOW("w17", x = rp->p[2]++) SHOW("w18", *(rp->p + 1) *= 2) \
    SHOW("w19", rec.v = 3; g = &rec.v; g[0] += 1.5; x = rec.v; g = was) SHOW("w20", g = local + 1; *g *= 2; --*(g - 1); x = local[0] + local[1]; g = was) \
    SHOW("p1", g += 2) SHOW("p2", g++) SHOW("p3", g = g + 1) SHOW("p4", g -= -1) SHOW("p5", x = &g[2] - g) SHOW("p6", x = sizeof *g + sizeof g[0]) }
#define T float
#define g g_f
#define base base_f
#define gg gg_f
#define rec rec_f
#define rp rp_f
#define first first_f
ACCESS(f)
#undef T
#undef g
#undef base
#undef gg
#undef rec
#undef rp
#undef first
#define T double
#define g g_d
#define base base_d
#define gg gg_d
#define rec rec_d
#define rp rp_d
#define first first_d
ACCESS(d)
#undef T
#undef g
#undef base
#undef gg
#undef rec
#undef rp
#undef first
#define T short
#define g g_s
#define base base_s
#define gg gg_s
#define rec rec_s
#define rp rp_s
#define first first_s
ACCESS(s)
#undef T
#undef g
#undef base
#undef gg
#undef rec
#undef rp
#undef first
#define T int
#define g g_i
#define base base_i
#define gg gg_i
#define rec rec_i
#define rp rp_i
#define first first_i
ACCESS(i)
#undef T
#undef g
#undef base
#undef gg
#undef rec
#undef rp
#undef first
int main(void) { run_f(); run_d(); run_s(); run_i(); return 0; }
