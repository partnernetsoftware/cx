/* Records too large for the 4 KiB expression frame, by value: parameters and results from just below that size to
 * 64 KiB, several in one call, nested calls, function pointers, recursion, a variadic argument, a VLA bound that
 * reads one, member access of a result, both arms of ?:, comma and compound literals. */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#define REC(N) typedef struct { unsigned char b[N]; } R##N; \
    static R##N make##N(int k) { R##N r; for (int i = 0; i < N; i++) r.b[i] = (unsigned char)(i * 7 + k); return r; } \
    static int sum##N(R##N r, int k) { int s = k; for (int i = 0; i < N; i++) s = s * 31 % 65521 + r.b[i]; \
        memset(r.b, 0, sizeof r.b); return s; } \
    static R##N next##N(R##N r) { for (int i = 0; i < N; i++) r.b[i]++; return r; } \
    static void run##N(void) { \
        R##N a = make##N(3), b; \
        R##N (*volatile np)(R##N) = next##N; \
        int (*volatile sp)(R##N, int) = sum##N; \
        b = np(next##N(np(a))); \
        printf("%d %d %d %d %d\n", N, sum##N(a, 1), sp(a, 1), sp(b, 2), sum##N(np(next##N(b)), 3)); \
        printf("%d %d %d\n", make##N(5).b[N - 1], a.b[N - 1], next##N(make##N(9)).b[0]); }

REC(4072) REC(4080) REC(4081) REC(4088) REC(4096) REC(4097) REC(8191) REC(65536)

typedef struct { int n; long long m[700]; double d; } Mix;
typedef union { int i[1500]; char c[6001]; } Uni;

static Mix mix(int k) { Mix m; for (int i = 0; i < 700; i++) m.m[i] = (long long)i * k; m.n = k; m.d = k + 0.5; return m; }
static int many(int a, Mix x, char c, Mix y, float f, Mix z, double d, Uni u, long long l) {
    int s = a + (int)x.m[699] + c + (int)y.m[1] * 3 + (int)f * 5 + z.n * 7 + (int)d * 11 + u.c[6000] * 13 + (int)l;
    x.m[699] = y.m[1] = z.n = u.c[6000] = 0;
    return s + (int)(x.d * 2) + (int)(y.d * 2) + (int)(z.d * 2);
}
static Mix deeper(Mix m, int n) {
    Mix saved = m;
    m.m[n] += n;
    if (n) m = deeper(m, n - 1);
    m.n += saved.n;
    return m;
}
static Mix fold(int n, ...) {
    va_list ap;
    Mix t = mix(0);
    va_start(ap, n);
    while (n--) {
        Mix v = va_arg(ap, Mix);
        int w = va_arg(ap, int);
        for (int i = 0; i < 700; i++) t.m[i] += v.m[i] * w;
        t.d += v.d;
    }
    va_end(ap);
    return t;
}
static int bound(Mix m, int row[][m.n], int k) { return (int)(sizeof row[0] / sizeof row[0][0]) + row[1][k]; }
static int last(Uni *u) { u->c[0]++; return u->c[6000]; }

int main(void) {
    run4072(); run4080(); run4081(); run4088(); run4096(); run4097(); run8191(); run65536();
    Mix a = mix(2), b = mix(3), t;
    static Uni u;
    u.c[6000] = 4;
    int (*volatile mp)(int, Mix, char, Mix, float, Mix, double, Uni, long long) = many;
    Mix (*volatile dp)(Mix, int) = deeper;
    printf("%d %d\n", many(1, a, 2, b, 3.f, mix(4), 5.0, u, 6), mp(1, mix(5), 2, a, 3.f, b, 5.0, u, 6));
    t = dp(deeper(a, 60), 30);
    printf("%d %lld %lld %.1f %d %.1f\n", t.n, t.m[30], t.m[60], t.d, a.n, a.d);
    t = fold(3, a, 1, mix(10), 2, b, 100);
    printf("%lld %.1f\n", t.m[699], t.d);
    int grid[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    printf("%d\n", bound(b, grid, 2));
    for (int i = 0; i < 4; i++) {
        t = i & 1 ? mix(i) : (a.n++, deeper(mix(i + 20), 2));
        printf("%d %d %lld %d\n", a.n, t.n, t.m[2], (i & 1 ? mix(i + 5) : b).n);
    }
    long long total = 0;
    for (int i = 0; i < 600; i++) total += mix(i).m[2] + sum4097(make4097(i), i);
    printf("%lld\n", total);
    Uni *keep = &(Uni){.c = {[6000] = 9, [1] = 1}};
    int before = last(keep);
    printf("%d %d %d\n", before, keep->c[0], last(&(Uni){.i = {[1499] = 1}, .c = {[6000] = 7}}));
    return 0;
}
