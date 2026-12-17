#include <stdio.h>

/* Record arguments passed by value through function pointers whose prototype
 * also names a floating or record result, crossed with how the pointer is reached. */
typedef struct { double a; long b; char c; } S;
struct P { long x, y; };
typedef struct P PT;
union U { long l; double d; };
struct Big { long v[6]; };

static S bump(S s) { s.b++; s.a *= 2; return s; }
static double sum_p(struct P p) { return p.x + p.y * 0.5; }
static PT swap(const PT p) { PT r = { p.y, p.x }; return r; }
static double pick(int k, struct P p, double d, union U u) { return k + p.x * 10 + p.y * 100 + d + u.l; }
static long big_sum(struct Big b) { long s = 0; for (int i = 0; i < 6; i++) { s += b.v[i]; b.v[i] = 0; } return s; }
static struct Big big_rev(struct Big b) { struct Big r; for (int i = 0; i < 6; i++) r.v[i] = b.v[5 - i]; return r; }

typedef double (*PickFn)(int, struct P, double, union U);
struct Ops {
    S (*bump)(S);
    double (*sum)(struct P);
    PickFn pick;
};

int main(void) {
    S s = { 1.5, 2, 'c' };
    struct P p = { 3, 4 };
    union U u;
    u.l = 7;
    struct Big big = { { 1, 2, 3, 4, 5, 6 } };

    S (*lb)(S) = bump;
    double (*ls)(struct P) = sum_p;
    PT (*lw)(const PT) = swap;
    static double (*sp)(int, struct P, double, union U) = pick;
    long (*lbig)(struct Big) = big_sum;
    struct Big (*lrev)(struct Big) = big_rev;
    struct Ops ops = { bump, sum_p, pick };
    struct Ops *po = &ops;
    PickFn arr[2] = { pick, pick };

    S r1 = lb(s);
    S r2 = ops.bump(r1);
    double d1 = ls(p) * 2.0;
    double d2 = po->sum(p) + 0.25;
    PT w = lw(p);
    double d3 = sp(1, p, 0.5, u);
    double d4 = arr[1](2, w, 0.25, u) - ops.pick(0, p, 0, u);
    long b1 = lbig(big);
    struct Big rv = lrev(big);
    printf("%.1f %ld %c | %.1f %ld %c | %.1f %ld\n", r1.a, r1.b, r1.c, r2.a, r2.b, r2.c, s.a, s.b);
    printf("%.2f %.2f %ld %ld %.2f %.2f\n", d1, d2, w.x, w.y, d3, d4);
    printf("%ld %ld %ld %ld\n", b1, big.v[0], rv.v[0], rv.v[5]);
    return 0;
}
