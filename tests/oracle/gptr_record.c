/* Compound assignment and ++ / -- on members reached through a global record pointer, and on global pointers to pointers. */
#include "gptr_base.h"
typedef struct { unsigned char f; short h; unsigned bit : 5; int s : 7; int z; signed char a[3]; int *q; float w; double v; _Bool t; struct { short x; long y; } in; } S;
static int ints[16];
static S b[4], *gs; S *gp; extern S *ge; S *ge;
static int *pb[4], **ps;
static void init(void) {
    memset(b, 0, sizeof b);
    for (int j = 0; j < 4; j++) {
        S *p = &b[j]; p->f = 200 + j; p->h = -5 * j; p->bit = 20 + j; p->s = -30 - j; p->z = -j; p->a[0] = -128; p->a[1] = 126;
        p->q = ints + 4 + j; p->w = j + .5f; p->v = -j - .25; p->in.x = 32767 - j; p->in.y = j; pb[j] = ints + 5 + j;
    }
}
static void dump(const char *form, double r, int step) {
    gp_h = 2166136261u;
    for (int j = 0; j < 4; j++) {
        S *p = &b[j]; int v[12] = {p->f, p->h, p->bit, p->s, p->z, p->a[0], p->a[1], (int)(p->q - ints), p->t, p->in.x, (int)p->in.y, (int)(pb[j] - ints)};
        gp_mix(v, sizeof v); gp_mix(&p->w, sizeof p->w); gp_mix(&p->v, sizeof p->v);
    }
    printf("%s = %g %d %08x\n", form, r, step, gp_h);
}
#define ONE(G, e) { init(); G = b; double r = (double)(e); dump(#e, r, (int)(G - b)); }
#define FIELD(G, M) ONE(G, G->M += 3) ONE(G, G->M -= 3) ONE(G, G->M *= 3) ONE(G, G->M /= 3) ONE(G, G->M++) ONE(G, ++G->M) ONE(G, G->M--) ONE(G, --G->M) \
    ONE(G, G[i].M += 3) ONE(G, G[i].M++) ONE(G, ++G[1].M) ONE(G, (*G).M -= 2) ONE(G, --(*G).M) ONE(G, G[i + 1].M = 1)
#define INTEGER(G, M) FIELD(G, M) ONE(G, G->M |= 9) ONE(G, G->M &= 9) ONE(G, G->M ^= 9) ONE(G, G->M <<= 1) ONE(G, G->M >>= 1) ONE(G, G->M %= 3) ONE(G, G[i].M |= 9) ONE(G, (*G).M ^= 9)
#define POINTER(e) { init(); ps = pb; long r = (long)((e) - ints); dump(#e, r, (int)(ps - pb)); }
int main(void) {
    int i = 1;
    INTEGER(gs, f) INTEGER(gs, h) INTEGER(gs, bit) INTEGER(gs, s) INTEGER(gs, z) INTEGER(gs, a[i]) INTEGER(gs, in.x) INTEGER(gs, in.y) FIELD(gs, w) FIELD(gs, v)
    INTEGER(gp, f) INTEGER(gp, bit) FIELD(gp, w) INTEGER(ge, h) INTEGER(ge, s) FIELD(ge, v)
    ONE(gs, gs->t |= 2) ONE(gs, gs->t += 3) ONE(gs, gs[i].t++) ONE(gs, gs->t = 8)
    POINTER(ps[i] += 3) POINTER(ps[1] -= 1) POINTER(*ps += 2) POINTER(*(ps + 1) -= 2) POINTER(*(ps) += 1) POINTER((*ps)++) POINTER(++*ps)
    POINTER(--*(ps + 1)) POINTER((*(ps))--) POINTER(ps[i + 1]++) POINTER(*ps++) POINTER(*++ps) POINTER(*ps++ += 1) POINTER(*(ps += 1) += 1)
    { init(); gs = b; long r = (long)((gs[i].q += 2) - ints); dump("q+=", r, 0); r = (long)(gs->q++ - ints); dump("q++", r, 0); *gs->q += 7; dump("*q", *gs->q, 0); }
    return 0;
}
