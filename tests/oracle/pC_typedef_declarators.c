// covers: C99-6.7.1
/* One typedef declares several names: each has its own stars, qualifiers, brackets and parameters. */
#include <stdio.h>
struct S { int a; };
typedef const struct S *(*F)(int);
typedef struct S *(*G)(int);
typedef const struct R { int b; } CR, *PR, V[2];
typedef struct { short s; } U, *UP, UA[3];
typedef int *IP, I, IA[2], (*IF)(int), FI(int);
typedef const char *CS, C;
typedef unsigned long long ull, *ullp;
typedef IP *IQ;
typedef enum { A1, A2 } E, *EP;
typedef const I CI, *CIP;
typedef struct Q Q, *QP;
struct Q { QP next; int v; };
typedef QP const CQP, *QPP;
typedef struct N { struct N *n; struct In { char c; } in; } *NP, NN;
typedef void Vd, *VP, (*VF)(void), VFn(int, char);
typedef double D, *DP, DA[4];
static const struct S one = {1}; static struct S two = {2};
static const struct S *f(int x) { return x ? &one : 0; }
static struct S *g(int x) { return x ? &two : 0; }
typedef struct { int v[3]; } T3;
static T3 three(int x) { T3 t = {{0}}; t.v[2] = x; return t; }
static int inc(int x) { return x + 1; }
static void vf(int a, char b) { printf("vf %d %d\n", a, b); }
#define K(p) _Generic(p, const struct S *(*)(int): 1, struct S *(*)(int): 2, default: 3)
#define L(p) _Generic(p, const struct R *: 1, struct R *: 2, const int *: 4, int *: 5, const char *: 6, char *: 7, default: 3)
typedef struct S *const Fixed, *Loose, *const volatile Kept, *(*Make)(int), *Plain;
#define M(p) _Generic(p, struct S *const *: 1, struct S *const volatile *: 2, struct S **: 3, default: 4)

int main(void) {
    F a = f; G b = g; CR r = {4}; PR p = &r; V v = {{1}, {2}}; UA ua = {{1}, {2}, {3}}; UP up = ua + 1; U u = *up;
    I i = 3; IP ip = &i; IA ia = {7, 8}; IF fn = inc; FI *fi = inc; CS cs = "hey"; C c = 'x'; ull w = ~0ull; ullp wp = &w;
    IQ iq = &ip; E e = A2; EP ep = &e; CI ci = 9; CIP cip = &ci; Q q = {0, 5}; CQP cq = &q; QPP qq; QP qx = &q; struct N n = {0, {3}}; NP np = &n; NN nn = n;
    VP vp = &i; VFn *vfn = vf; D d = 1.5; DP dp = &d; DA da = {1, 2, 3, 4}; struct In in = {6};
    qq = &qx; vfn(3, 4);
    printf("%d %d %d\n", K(a), K(b), a(1)->a + b(1)->a);
    printf("%d %d %d %d %d %d\n", L(&r), L(p), L(cip), L(&i), L(&c), L(cs));
    printf("%d %d %d %d %d %d %d\n", r.b, p->b, v[1].b, (int)sizeof(V), up->s, u.s, (int)sizeof(UA));
    printf("%d %d %d %d %d %s %c %llu\n", *ip, ia[1], fn(1), fi(2), **iq, cs, c, *wp);
    printf("%d %d %d %d %d %d %d %d\n", *ep, *cip, cq->v, (*qq)->v, np->in.c, nn.in.c, in.c, *(int *)vp);
    printf("%g %g %d %d\n", *dp, da[3], (int)sizeof(DA), (int)sizeof(VF));
    {
        typedef const struct S *(*In)(int), Const, Three[3];
        typedef struct Tag { int a, b; } *(*Give)(int), Tag, *const End;
        typedef T3 (*By)(int), Two[2];
        In in1 = f;
        Give give = 0;
        By by = three;
        Two few = {{{1}}, {{2, 3, 4}}};
        Const k = {8};
        Three all = {{1}, {2}, {3}};
        struct Tag tag = {5, 6};
        End end = &tag;
        printf("%d %d %d %d %d\n", in1(1)->a, give == 0, by(4).v[2], few[1].v[2], k.a + all[2].a);
        printf("%d %d %d\n", end->b, (int)sizeof(Tag), K(in1));
    }
    {
        typedef FI *Free, *const Held;
        Free a = inc;
        Held b = inc;
        printf("%d %d %d\n", _Generic(&a, int (**)(int): 1, int (*const *)(int): 2),
               _Generic(&b, int (**)(int): 1, int (*const *)(int): 2), a(1) + b(2));
    }
    {
        Fixed a1 = &two;
        Loose a2 = &two;
        Kept a3 = &two;
        Make a4 = g;
        Plain a5 = a4(1);
        printf("%d %d %d %d %d\n", M(&a1), M(&a2), M(&a3), M(&a5), a1->a + a2->a + a3->a + a5->a);
    }
    return 0;
}
