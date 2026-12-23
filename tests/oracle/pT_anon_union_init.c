/* Initializers of unions and anonymous members: one union takes one value, braces may surround
 * an anonymous member, and a later member of a union replaces the whole union. */
#include <stdio.h>

static int gi[2] = {10, 20};

struct A { int k; union { int x; float f; }; int z; };
struct B { int k; struct { int x, y; }; int z; };
struct C { int k; union { struct { short a, b; }; int w; struct { char c[4]; int d; }; }; int z; };
union U { int x; struct { short a, b; }; int r[2]; };
union V { short s[3]; int x; int *p; };
struct D { union V v; int n; union V w[2]; };
union M { struct { unsigned char a, b, c, d; } m1; signed char m2; };
struct N { int k; union M u; int z; };

#define A1 {1, {2}, 3}
#define A2 {1, 2, 3}
#define A3 {.x = 70000, .f = 0, .z = 4, .k = 5}
#define B1 {1, {2, 3}, 4}
#define B2 {1, {2}, 4, .y = 5}
#define C1 {1, {{2, 3}}, 4}
#define C2 {.w = -1, .c = {1, 2}, .z = 6}
#define C3 {1, {.d = 7, .c = "x"}, 8}
#define U1 {.x = -1, .a = 3}
#define U2 {.a = 1, .b = 2}
#define U3 {.r = {5, 6}, .b = 7}
#define D1 {.v.s = {1, 2, 3}, .v.x = 5, .n = 6, .w = {[0] = {.s = {7, 8, 9}}, [1] = {4}}, .w[0].x = 1}
#define D2 {.v = {.p = gi}, .v = {.x = 0}, .w = {[1].p = gi + 1}, .w[1].s[0] = 3}
/* m1 is the member named last, so all of it is specified: what no designator names is 0. */
#define N1 {.k = 1, .u = {.m2 = 55}, .u.m1.b = 69, .z = 3}
#define N2 {1, {.m2 = 55}, .u.m1 = {.c = 70}, .z = 3}
#define N3 {.u.m2 = 55, .u.m1.d = 71, .z = 3}
#define AV {A1, A2, [1].f = 0, [3] = {1, {.x = 9}}}
#define UV {U1, U2, {.a = 4, .b = 5}, [0].r[1] = 9}
#define VV {[0] = {.s = {68, 69, 70}}, [0].x = 55, [1] = {.s[2] = 18}, [1] = {1}}

static void a(const struct A *v) { printf("%d %d %d|", v->k, v->x, v->z); }
static void b(const struct B *v) { printf("%d %d %d %d|", v->k, v->x, v->y, v->z); }
static void c(const struct C *v) { printf("%d %d %d %d %d|", v->k, v->a, v->b, v->d, v->z); }
static void u(const union U *v) { printf("%d %d %d|", v->a, v->b, v->r[1]); }
static void d(const struct D *v) {
    printf("%d %d %d|", v->v.x, v->v.s[2], v->n);
    printf("%d %d %d|", v->w[0].x, v->w[0].s[2], v->w[1].s[0]);
}
static void n(const struct N *v) { printf("%d %d %d %d %d %d|", v->k, v->u.m1.a, v->u.m1.b, v->u.m1.c, v->u.m1.d, v->z); }
static int dirty(void) {
    volatile unsigned char v[1024];
    for (int i = 0; i < 1024; i++) v[i] = 0xa5;
    return v[7];
}

#define SHOW(P) \
    a(&P##a1); a(&P##a2); a(&P##a3); b(&P##b1); b(&P##b2); printf("\n"); \
    c(&P##c1); c(&P##c2); c(&P##c3); u(&P##u1); u(&P##u2); u(&P##u3); printf("\n"); \
    d(&P##d1); printf("%d %d|", P##d2.v.x, P##d2.v.p == 0); printf("%d %d\n", P##d2.w[1].s[0], P##d2.w[1].s[1]); \
    n(&P##n1); n(&P##n2); n(&P##n3); printf("\n"); \
    for (int i = 0; i < 4; i++) a(&P##av[i]); \
    for (int i = 0; i < 3; i++) u(&P##uv[i]); \
    for (int i = 0; i < 2; i++) printf("%d %d ", P##vv[i].x, P##vv[i].s[2]); \
    printf("\n")

#define DEFINE(S, P) \
    S struct A P##a1 = A1, P##a2 = A2, P##a3 = A3; \
    S struct B P##b1 = B1, P##b2 = B2; \
    S struct C P##c1 = C1, P##c2 = C2, P##c3 = C3; \
    S union U P##u1 = U1, P##u2 = U2, P##u3 = U3; \
    S struct D P##d1 = D1, P##d2 = D2; \
    S struct N P##n1 = N1, P##n2 = N2, P##n3 = N3; \
    S struct A P##av[4] = AV; \
    S union U P##uv[3] = UV; \
    S union V P##vv[2] = VV

DEFINE(static, f);

static void in_static(void) { DEFINE(static, s); SHOW(s); }
static void in_auto(void) { DEFINE(, l); SHOW(l); }

int main(void) {
    SHOW(f);
    in_static();
    if (dirty()) in_auto();
    return 0;
}
