#include <stdio.h>
struct rec { long a, b, c; };
static int plain(int n) { return n * 2; }
static int other(int n) { return n * 3; }
static double real(double a, float b) { return a / 2 + b; }
static struct rec record(struct rec r, double d) { struct rec s = {r.c, r.b + (long)d, r.a}; return s; }
typedef int (*fn)(int);
struct holder { int n; int (***ppp)(int); int (**pp)(int); };
static int (*g)(int) = plain;
static int (**gg)(int) = &g;
static int (***ggg)(int) = &gg;
static fn *get(int n) { return n ? gg : 0; }
static int through(int (***p)(int), int n) { return (**p)(n) + (***p)(n); }

int main(void) {
    int (*n)(int) = plain;
    int (**nn)(int) = &n;
    int (***nnn)(int) = &nn;
    int (****q)(int) = &nnn;
    fn table[2] = {plain, other}, *row = table, *rows[2] = {table, &table[1]}, grid[2][2] = {{plain, other}, {other, plain}};
    double (*r)(double, float) = real, (**rr)(double, float) = &r, (***rrr)(double, float) = &rr;
    struct rec (*s)(struct rec, double) = record, (**ss)(struct rec, double) = &s, (***sss)(struct rec, double) = &ss;
    struct rec v = {1, 2, 3};
    struct holder h = {1, &nn, &n}, *hp = &h;

    printf("%d %d %d\n", (*n)(1), (**n)(2), (***n)(3));
    printf("%d %d %d\n", (*nn)(4), (**nn)(5), (***nn)(6));
    printf("%d %d %d\n", (**nnn)(4), (***nnn)(5), (****nnn)(6));
    printf("%d %d %d\n", (***q)(4), (****q)(5), (*****q)(6));
    printf("%d %d %d\n", (*nn[0])(4), (*nnn[0])(5), nnn[0][0](6));
    printf("%d %d %d\n", (**h.ppp)(4), (***hp->ppp)(5), (**hp->pp)(6));
    printf("%d %d %d\n", (**rows[1])(4), (*rows[1])(5), (**rows)(6));
    printf("%d %d\n", (*grid[1])(4), grid[1][1](5));
    printf("%d %d %d\n", (**get(1))(4), (*get(1))(5), (*row)(6));
    printf("%d %d %d\n", (**&nn)(4), (*&n)(5), (***&nnn)(6));
    printf("%d %d %d\n", (**ggg)(4), (***ggg)(5), through(&nn, 6));
    fn f = **nnn;
    int (**ff)(int) = *nnn;
    int (***fff)(int) = *q;
    printf("%d %d %d\n", f(4), (*ff)(5), (**fff)(6));
    **nnn = other;
    printf("%d %d\n", n(4), (**nnn == other) + (*nnn == &n) * 2);
    *nnn = &table[0];
    printf("%d\n", (**nnn)(4));
    printf("%g %g\n", (**rrr)(3, 1), (***rrr)(5, 1));
    v = (**sss)(v, 7);
    printf("%ld %ld %ld %ld\n", v.a, v.b, v.c, (***sss)(v, 1).b);
    return 0;
}
