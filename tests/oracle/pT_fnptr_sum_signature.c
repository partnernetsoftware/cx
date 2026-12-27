// covers: C99-6.5.2.2 C99-6.5.6
/* The sum of a pointer to a pointer to function and an integer, on either side of the +, has the type of the pointer:
 * a call through it converts the arguments to the parameters. The pointer is a local, a static, a member, a row, a
 * parameter, the result of a call and a cast. */
#include <stdarg.h>
#include <stdio.h>
static int medium = 300, large = 70000;
static double part = 0.5;

struct pair { double a, b; };
struct wide { long a, b, c; };
typedef double (*mix)(double, int, float);
typedef int (*narrow)(signed char, unsigned short, _Bool);
typedef double (*rec)(struct pair, float, int);
typedef struct wide (*big)(struct wide, _Bool, double);
typedef double (*var)(int, ...);

static double sum(double a, int b, float c) { return a * 100 + b * 10 + c; }
static double sub(double a, int b, float c) { return a - b - c; }
static int add3(signed char a, unsigned short b, _Bool c) { return a + b + c; }
static int sub3(signed char a, unsigned short b, _Bool c) { return a - b - c; }
static double rsum(struct pair p, float c, int d) { return p.a + p.b * 10 + c * 100 + d; }
static double rsub(struct pair p, float c, int d) { return p.a - p.b - c - d; }
static struct wide up(struct wide p, _Bool c, double d) { p.a += c; p.c += d; return p; }
static struct wide down(struct wide p, _Bool c, double d) { p.a -= c; p.c -= d; return p; }
static double reals(int n, ...) {
    va_list ap;
    double s = 1;
    va_start(ap, n);
    while (n--) s = s * 3 + va_arg(ap, double);
    va_end(ap);
    return s;
}

static mix table[3] = {sum, sub, sum};
static mix grid[2][2] = {{sum, sum}, {sum, sub}};
static mix *middle = table + 1;
struct box { char pad; mix *p; mix a[2]; };

static mix *step(mix *p, int n) { return n + p; }
static mix pick(mix *p, int n) { return *(p + n); }
static double param(mix p[], int i) { return (*(p + i))(1, 2, 3) + (*(i + p))(1, 2, 3); }

int main(void) {
    static mix own[2] = {sum, sub};
    struct box b = {1, table, {sum, sub}}, *c = &b;
    mix *p = table, k;
    void *v = table;
    int i = 1;
    long l = 1;
    unsigned char u = 1;
    printf("%g %g\n", (*(p + i))(1, 2, 3), (*(i + p))(1, 2, 3));
    printf("%g %g\n", (*(p + l))(1, 2, 3), (*(u + p))(1, 2, 3));
    printf("%g %g\n", (*(table + i))(1, 2, 3), (*(1 + table))(1, 2, 3));
    printf("%g %g\n", (*(&table[2] - i))(1, 2, 3), (*(p + i * 2 - 1))(1, 2, 3));
    printf("%g %g\n", (*(middle - i))(1, 2, 3), (*(middle + 0))(1, 2, 3));
    printf("%g %g\n", (*(own + i))(1, 2, 3), (*(grid[i] + i))(1, 2, 3));
    printf("%g %g\n", (*(c->p + i))(1, 2, 3), (*(b.a + i))(1, 2, 3));
    printf("%g %g\n", (*(step(p, 0) + i))(1, 2, 3), (*step(p, i))(1, 2, 3));
    printf("%g %g\n", (*((mix *)v + i))(1, 2, 3), (p + i)[0](1, 2, 3));
    printf("%g %g\n", (*(i ? p + i : p))(1, 2, 3), (***(p + i))(1, 2, 3));
    printf("%g %g\n", (*(p + (&table[2] - p) - 1))(1, 2, 3), (k = *(p + i))(1, 2, 3));
    printf("%g %g\n", pick(p, i)(1, 2, 3), param(table, i));
    printf("%g\n", (*(p + ((*(p + i))(1, 2, 3) < 0)))(1, 2, 3));

    narrow n[2] = {add3, sub3}, *np = n;
    rec r[2] = {rsum, rsub}, *rp = r;
    big w[2] = {up, down}, *wp = w;
    var x[2] = {reals, reals}, *xp = x;
    struct pair q = {1, 2};
    struct wide t = {1, 2, 3};
    printf("%d %d\n", (*(np + i))(medium, large, part), (*(i + np))(medium, large, part));
    printf("%g\n", (*(rp + i))(q, 3, 4.75));
    t = (*(wp + i))(t, part, 2);
    printf("%ld %ld %ld\n", t.a, t.b, t.c);
    printf("%g\n", (*(xp + i))(2, 1.5f, 2.5));
    return 0;
}
