#include <stdarg.h>
#include <stdio.h>

/* A record parameter has the alignment of its type, whatever the number and the kinds of the other parameters. */
typedef struct { _Alignas(16) char c[20]; int t; } wide;
typedef struct { int k; _Alignas(16) double d; } inner;
typedef struct { char a; inner r; short s; } outer;
typedef struct { _Alignas(64) int v; } line;

#if defined __aarch64__ && defined __GNUC__ && !defined __clang__ && !defined __cx__
#define KEPT 16 /* gcc 11 for arm64 gives the copy of a parameter no more; the parameter has the alignment of its type */
#else
#define KEPT 64
#endif
static int low(const void *p, int n) { return (int)((unsigned long long)p & (unsigned long long)(n - 1)); }

static int one(wide q) { return low(&q, 16) + q.t + q.c[19]; }
static int second(int k, wide q) { return low(&q, 16) + k + q.t; }
static int three(wide a, wide b, wide c) { return low(&a, 16) + low(&b, 16) + low(&c, 16) + a.t + b.t * 2 + c.t * 3; }
static int mixed(int a, inner r, char b, outer t, double d, wide q) {
    _Alignas(16) char x[3];
    x[1] = b;
    return low(&r, 16) + low(&t, 16) + low(&t.r, 16) + low(&q, 16) + low(x, 16) + a + r.k + (int)r.d + x[1] + t.a +
           t.r.k + (int)t.r.d + t.s + (int)d + q.t;
}
static int stack(int a, int b, int c, int d, int e, int f, wide q, int g, inner r, line l) {
    return low(&q, 16) + low(&r, 16) + low(&l, KEPT) + a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + q.t + g * 7 + r.k + l.v;
}
static int rest(wide q, int n, ...) {
    va_list ap;
    int s = low(&q, 16) + q.t;
    va_start(ap, n);
    for (int i = 0; i < n; i++) s = s * 3 + va_arg(ap, int);
    va_end(ap);
    return s;
}
static wide make(int k) {
    wide q;
    for (int i = 0; i < 20; i++) q.c[i] = (char)(k + i);
    q.t = k * 100;
    return q;
}
static int again(line l, int k) { return low(&l, KEPT) + l.v + (k ? again(l, k - 1) : 0); }

int main(void) {
    wide q = make(3);
    inner r = { 4, 5.5 };
    outer t = { 1, { 2, 3.5 }, 4 };
    line l = { 9 };
    int (*p)(int, wide) = second;
    printf("%d %d %d\n", one(q), second(1, q), three(q, make(1), q));
    printf("%d\n", mixed(1, r, 2, t, 6.5, q));
    printf("%d\n", stack(1, 2, 3, 4, 5, 6, q, 7, r, l));
    printf("%d %d %d\n", rest(q, 3, 1, 2, 3), p(5, make(2)), again(l, 5));
    return 0;
}
