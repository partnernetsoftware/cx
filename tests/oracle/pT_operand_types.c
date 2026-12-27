/* Operands that look like the ones C does not have: structures beside a comma or in both arms, pointers in a condition,
 * a floating argument for an integer, and an integer index that began as a floating value. */
#include <stdio.h>
struct r { int a; double b; }; union u { int i; float f; };
struct r first = {1, 1.5}, second = {2, 2.5};
static int take(int a, long long b) { return (int)(a + b); }
static double floating(double a, float b) { return a + b; }
static int inside(struct r r, int n, double d) { return r.a + n + (int)d; }
static struct r give(int n) { return n ? first : second; }
static int point(const int *p, const void *q) { return (p != 0) + (q != 0); }
static int later(struct r *, double, int);
int main(void) {
    int n = 1, a[4] = {10, 20, 30, 40}, *p = a, *q = a + 3; double d = 2.75; float f = 1.5f; union u u = {7}; struct r *pr = &first;
    (void)first; (void)first, n++; (void)(n ? first : second);
    printf("%d %d %d\n", (n ? first : second).a, ((void)first, second).a, pr->a);
    printf("%d\n", (first = second).a);
    printf("%d %d %d\n", take(d, d + 1), inside(first, f, 2), inside(give(0), 'a', d));
    printf("%.2f %.2f %d\n", floating(1, 2), floating(n, a[1]), later(pr, 3, d * 2));
    printf("%d %d %d %d\n", a[(int)d], a[(int)f], p[n = 1], *(p + (int)f));
    printf("%d %d %d %d\n", !p, p && d, p ? 1 : 2, !d || q);
    printf("%d %d %d %d\n", (int)(q - p), q > p, (int)(1 + p - a), *(1 + p));
    printf("%d %d %d\n", (int)d % 2, ~(int)d, (int)d << 1);
    printf("%lld %d\n", (long long)(p - a) & 7, (int)((unsigned long long)p % sizeof(int)));
    n = d; d = n; f = 'a'; n += 1.5; d -= n; p += 1; p -= n - 4; ++*p; ++first.a; ++pr->b; (*p)++; --u.i;
    printf("%d %.2f %.2f %d %d %.2f %d\n", n, d, f, *p, first.a, first.b, u.i);
    printf("%d %d %d\n", point(0, p), point(p, 0), point(a, &d));
    switch ((int)d) { default: n = 3; }
    if (p) n++;
    for (; p; p = 0) n++;
    while (!p) { n++; p = a; }
    do n++; while (!p);
    printf("%d\n", n);
    return 0;
}
static int later(struct r *r, double d, int n) { return r->a + (int)d + n; }
