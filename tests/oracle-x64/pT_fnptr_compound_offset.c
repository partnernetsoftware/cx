// covers: C99-6.5.2.2 C99-6.5.16.2
/* p += n and p -= n, where n is the result of a call through a pointer to function with other parameters: the call
 * through *(p += n) converts its arguments to the parameters of the function that p selects. */
#include <stdarg.h>
#include <stdio.h>
static int medium = 300, large = 70000;
static double part = 0.5, more = 4.75;

struct pair { double a, b; };
struct wide { long a, b, c; };
typedef double (*mix)(double, int, float);
typedef int (*narrow)(signed char, unsigned short, _Bool);
typedef double (*rec)(struct pair, float, int);
typedef struct wide (*big)(struct wide, _Bool, double);
typedef int (*var)(int, ...);
typedef int (*test)(int, double);
typedef int (*small)(float, _Bool, signed char);

static double sum(double a, int b, float c) { return a * 100 + b * 10 + c; }
static double sub(double a, int b, float c) { return a - b - c; }
static int add3(signed char a, unsigned short b, _Bool c) { return a + b + c; }
static int sub3(signed char a, unsigned short b, _Bool c) { return a - b - c; }
static double rsum(struct pair p, float c, int d) { return p.a + p.b * 10 + c * 100 + d; }
static double rsub(struct pair p, float c, int d) { return p.a - p.b - c - d; }
static struct wide up(struct wide p, _Bool c, double d) { p.a += c; p.c += d; return p; }
static struct wide down(struct wide p, _Bool c, double d) { p.a -= c; p.c -= d; return p; }
static int ints(int n, ...) {
    va_list ap;
    int s = 1;
    va_start(ap, n);
    while (n--) s = s * 7 + va_arg(ap, int);
    va_end(ap);
    return s;
}
static int reals(int n, ...) {
    va_list ap;
    double s = 1;
    va_start(ap, n);
    while (n--) s = s * 3 + va_arg(ap, double);
    va_end(ap);
    return (int)(s * 10);
}
static int above(int k, double a) { return a > k; }
static int tiny(float a, _Bool b, signed char c) { return a == 1 && b == 1 && c == 44; }
static int one(void) { return 1; }

struct sel { char pad; test t; small f; test row[2]; };
struct box { mix *p; int n; };

static mix table[3] = {sum, sub, sum};
static mix *g_at;

static void param(mix *p, struct sel *o) { printf("%g\n", (*(p += o->t(1, 3)))(1, 2, 3)); }

int main(void) {
    static struct sel s = {1, above, tiny, {above, above}};
    struct sel *o = &s;
    test f = above;
    mix *p;
    p = table; printf("%g\n", (*(p += o->t(1, 3)))(1, 2, 3));
    p = table; printf("%g\n", (*(p += s.t(1, 3)))(1, 2, 3));
    p = table; printf("%g\n", (*(p += f(1, 3)))(1, 2, 3));
    p = table; printf("%g\n", (*(p += one()))(1, 2, 3));
    p = table; printf("%g\n", (*(p = p + o->t(1, 3)))(1, 2, 3));
    p = table + 2; printf("%g\n", (*(p -= o->t(1, 3)))(1, 2, 3));
    p = table + 2; printf("%g\n", (*(p -= s.f(1, medium, medium)))(1, 2, 3));
    p = table; printf("%g\n", (*(p += o->row[o->t(1, 3)](o->f(1, medium, medium), 3)))(1, 2, 3));
    p = table; printf("%g\n", (***(p += o->f(1, medium, medium)))(1, 2, 3));
    p = table; printf("%g\n", (p += o->t(1, 3))[0](1, 2, 3));
    p = table; printf("%g\n", (p += o->t(1, 3) - 1)[o->t(1, 3)](1, 2, 3));
    p = table; printf("%g\n", (*(o->t(1, 3) ? p += o->t(1, 3) : p))(1, 2, 3));
    p = table; printf("%g\n", (*((p += o->t(1, 3)) + o->t(1, 3) - 1))(o->t(1, 3), 2, 3));

    mix *q;
    static mix *local;
    struct box b = {table, 0}, *c = &b;
    mix *row[2];
    p = table; printf("%g\n", (*(q = p += o->t(1, 3)))(1, 2, 3));
    local = table; printf("%g\n", (*(local += o->t(1, 3)))(1, 2, 3));
    g_at = table; printf("%g\n", (*(g_at += o->t(1, 3)))(1, 2, 3));
    printf("%g\n", (*(c->p += o->t(1, 3)))(1, 2, 3));
    printf("%g\n", (*(b.p -= o->t(1, 3) - 1))(1, 2, 3));
    row[0] = row[1] = table; printf("%g\n", (*(row[o->t(1, 3)] += o->t(1, 3)))(1, 2, 3));
    param(table, o);

    narrow n[2] = {add3, sub3}, *np = n;
    rec r[2] = {rsum, rsub}, *rp = r;
    big w[2] = {up, down}, *wp = w;
    var v[2] = {ints, reals}, *vp = v;
    printf("%d\n", (*(np += o->t(1, 3)))(medium, large, part));
    printf("%g\n", (*(rp += o->t(1, 3)))((struct pair){1, 2}, 3, more));
    struct wide x = (*(wp += o->f(1, medium, medium)))((struct wide){1, 2, 3}, part, 2);
    printf("%ld %ld %ld\n", x.a, x.b, x.c);
    printf("%d\n", (*(vp += o->t(1, 3)))(2, 1.5f, 2.5));
    printf("%d\n", (*(vp -= o->f(1, medium, medium)))(2, 3, 4));
    return 0;
}
