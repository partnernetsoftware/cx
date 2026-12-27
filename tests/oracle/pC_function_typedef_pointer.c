/* typedef F *P; with a function type F is the pointer type that typedef int (*P)(int); names. */
#include <stdio.h>
typedef int F(int);
typedef F *P;
typedef P P2;
typedef P *Q;
typedef double D(int);
typedef D *DP;
typedef void V(int);
typedef V *VP;
static int one(int x) { return x + 1; }
static int two(int x) { return x + 2; }
static double half(int x) { return x + 0.5; }
static int sum;
static void add(int x) { sum += x; }

/* functions with such a result */
static P get(int i) { return i ? two : one; }
extern P later(int i);
static P again(int i) { return get(i); }
static P id(P p) { return p; }
static DP dget(void) { return half; }
static VP vget(void) { return add; }

static P table[3] = { one, two, one };
static P2 open_table[] = { two, one };
static P single = two;
static P cleared[2];
static DP doubles[2] = { half, half };
static VP voids[2] = { add, add };
static Q rows[2];

struct S { int a; P m[2]; int b; };
static struct S s = { 1, { one, two }, 2 };
struct M { P f; P2 g; DP d; VP v; P grid[2][3]; union { P u; long l; } in; int z; };
struct W { P *p; Q q; F **r; Q a[2]; };

static int at(P *p, int i) { return p[i](10); }
static int through(struct M *m) { return m->f(1) + m->grid[1][2](10) + m->in.u(100); }

int main(void) {
    printf("%d %d\n", (int)sizeof table, (int)sizeof open_table);
    printf("%d %d %d %d\n", table[1](1), open_table[0](1), single(1), cleared[1] == 0);
    rows[1] = table;
    printf("%d %d\n", rows[1][1](1), (int)sizeof rows);
    cleared[1] = two;
    printf("%d %d %d\n", cleared[1](7), (int)(2 * doubles[1](3)), at(table, 1));
    voids[1](4);
    P t[2] = { one, two };
    printf("%d %d\n", t[1](1), sum);
    struct S c = s;
    printf("%d %d %d %d\n", c.a, c.m[0](1), c.m[1](1), c.b);

    struct M m;
    m.f = one; m.g = two; m.d = half; m.v = add; m.grid[1][2] = two; m.in.u = one; m.z = 9;
    m.v(1);
    printf("%d %d %g %d %d\n", m.f(4), m.g(4), m.d(4), sum, m.z);
    printf("%d\n", through(&m));
    struct W w;
    w.p = t; w.q = table; w.r = t; w.a[1] = table;
    printf("%d %d %d %d %d\n", (*w.p)(4), w.p[1](4), w.q[1](4), w.r[1](4), w.a[1][1](4));

    F *local[3];
    for (int i = 0; i < 3; i++) local[i] = i ? two : one;
    D *halves[2];
    halves[1] = half;
    printf("%d %d %g\n", local[0](4), local[2](4), halves[1](4));

    P q = get(1);
    P u;
    u = get(0);
    printf("%d %d %d\n", q(1), u(1), get(1)(1));
    q = sum ? get(0) : get(1);
    printf("%d %d %d\n", q(1), id(get(1))(1), again(1)(1));
    u = later(1);
    if (get(1) && get(0) != get(1)) printf("%d\n", u(1));
    DP d = dget();
    VP v = vget();
    v(3);
    printf("%d %d\n", (int)(2 * d(1)), sum);
    typedef int G(int);
    typedef G *K;
    K k = later(0);
    static K kept[2] = { one, two };
    K in[2] = { one, two };
    printf("%d %d %d\n", k(1), kept[1](1), in[1](1));
    return 0;
}
P later(int i) { return i ? two : one; }
