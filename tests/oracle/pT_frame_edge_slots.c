/* Functions whose scalar locals end just below, at and past the 4 KiB expression frame.  The temporaries that follow
 * straddle its end: arithmetic, subscripts, calls, a format that is not a literal, memory and math builtins, longjmp,
 * a variable length array and a small record result. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <setjmp.h>
#include <math.h>

#define D8(p) long long p##0 = k, p##1 = p##0 + 1, p##2 = k, p##3 = k, p##4 = k, p##5 = k, p##6 = k, p##7 = p##1 * 2;
/* 56 slots of the frame in eight objects */
#define D56(p) long long p##a[7] = {k, 1}, p##b[7] = {k, k + 2, 3, 4, 5, 6, 7}, p##c[7] = {k}, p##d[7] = {k, 9}, \
    p##e[7] = {1, k}, p##f[7] = {1, 2, k}, p##g[7] = {1, 2, 3, k}, p##h[7] = {1, 2, 3, 4, 5, 6, k};
#define S56(p) (sum(p##a) + sum(p##b) + sum(p##c) + sum(p##d) + sum(p##e) + sum(p##f) + sum(p##g) + sum(p##h))
static long long sum(const long long *p) { return p[0] + p[1] * 2 + p[2] * 3 + p[3] * 5 + p[4] * 7 + p[5] * 11 + p[6] * 13; }

typedef struct { int a; short b; char c[5]; } Rec;
static Rec rec(int a, int b, int c) { Rec r = {a, (short)b, {1, 2, (char)c, 4, 5}}; return r; }
/* one more slot in use at each step, so some step has the end of the frame between any two temporaries */
#define STEP(N) long long s##N = k + N; \
    printf(fmt, vla[k - 1][k], s##N + 0.5, "s", five((int)s##N, vla[0][1], 3, k * (int)(s##N - vla[0][1]), 5)); \
    *vp += (int)pow(s##N, vla[0][1]) + rec(k, (int)s##N, 1).b;
static int five(int a, int b, int c, int d, int e) { return a + b * 2 + c * 3 + d * 5 + e * 7; }

#define F(N, ...) static long long f##N(int k, const char *fmt, int *vp) { \
    D56(A) D56(B) D56(C) D56(D) D56(E) D56(F) D56(G) D56(H) __VA_ARGS__ \
    int (*volatile call)(int, int, int, int, int) = five; \
    jmp_buf env; \
    int n = k; \
    int vla[n][n + 1]; \
    char buf[60], to[8]; \
    vla[n - 1][n] = 5; vla[0][1] = 2; \
    printf(fmt, vla[n - 1][n], 3.5, "x", k); \
    printf("%d %.4f %d\n", N, pow(k + 1.0, vla[0][1] + (double)(k & 1)), call(k, five(1, 2, 3, vla[0][1], k), 3, call(1, 1, 1, 1, k), 5)); \
    *vp += k + (int)sizeof vla; \
    *vp ^= (k << 3) + (int)(Aa[0] * (k - (Bb[1] / (k + 1)))); \
    snprintf(buf, sizeof buf, fmt, 1, 2.0, "y", *vp); \
    memcpy(to, buf, 4); memset(to + 4, 'a' + k, 3); to[7] = 0; \
    STEP(1) STEP(2) STEP(3) STEP(4) STEP(5) STEP(6) STEP(7) STEP(8) \
    printf("%s|%d|%ld|%s", to, memcmp(to, buf, 4), strtol(buf + 0, 0, 10) + vla[0][1], buf); \
    volatile int seen = 0; \
    if (!setjmp(env)) { seen = k; longjmp(env, k); } \
    Rec r = rec(1, k * 2, 3); \
    r = rec(k, r.b, 6); \
    int w = r.c[2] * (k + r.c[4] * (r.a - (k ^ r.c[3]))); \
    long long z = (k + (Aa[0] * (k - (Bb[1] / (k + 1))))); \
    z += seen + r.b + w; \
    return S56(A) + S56(B) + S56(C) + S56(D) + S56(E) + S56(F) + S56(G) + S56(H) + z + *vp; }

F(0) F(1, D8(x)) F(2, D8(x) D8(y)) F(3, D8(x) D8(y) D8(z)) F(4, D8(x) D8(y) D8(z) D8(w))
F(5, D8(x) D8(y) D8(z) D8(w) D8(v)) F(6, D8(x) D8(y) D8(z) D8(w) D8(v) D8(u))

/* its end is where the helpers of the formatter keep their state */
F(7, D56(Q) D56(R) D56(S) D56(T))

typedef long long (*Fn)(int, const char *, int *);

int main(void) {
    static const Fn all[] = {f0, f1, f2, f3, f4, f5, f6, f7};
    int q = 3;
    for (int i = 0; i < 8; i++) {
        long long r = all[i](3 + i % 4, "%d %.2f %s %d\n", &q);
        printf("%lld %d\n", r, q);
    }
    return 0;
}
