/* GNU statement expressions inside larger expressions: the block's locals, loops and jumps leave the operands
 * that wait for the result alone. */
#include <stdio.h>

static long long g;
static int ga[4] = {1, 2, 3, 4};
struct rec { int n; struct { short s[3]; } in; };

static long long mix(long long a, long long b, long long c, long long d, long long e, long long f) {
    return a + 10 * b + 100 * c + 1000 * d + 10000 * e + 100000 * f;
}
static double fmix(double a, int b, double c, int d) { return a * 1000 + b * 100 + c * 10 + d; }
/* a record and a long double result wait in the frame while a later block fills more of it */
static int two(struct rec a, struct rec b, int c) { return a.n * 100 + a.in.s[2] * 10 + b.n + b.in.s[1] + c; }
#define FILL ({ int f[40]; for (int i = 0; i < 40; i++) f[i] = 7 * i + 1; f[39]; })
static int waiting(void) {
    int r = two(({ struct rec t = {3, {{1, 2, 4}}}; t; }), ({ (void)FILL; struct rec t = {5, {{6, 7, 8}}}; t; }), FILL);
    long double w = ({ long double t = 1.5L; t; }) - ({ long double f[6]; for (int i = 0; i < 6; i++) f[i] = i; f[5]; });
    w = ({ long double t = w; t; }) * (FILL > 0);
    return r + (int)(w * 2);
}
static int fact(int n) { return n < 2 ? 1 : n * ({ int m = n - 1; int r = fact(m); r; }); }

static int sum_to(int n) {
    return ({ int s = 0; for (int i = 1; i <= n; i++) { if (i % 5 == 0) continue; s += i; } s; });
}
static int find(const int *a, int n, int key) {
    for (int i = 0; i < n; i++) {
        int hit = 100 + ({ if (a[i] == key) return i; a[i]; });
        g += hit;
    }
    return -1;
}
static int early(int x) {
    int r = 5 * (x + ({ if (x > 3) goto out; x * 2; }));
    return r;
out:
    return -x;
}
static int big_locals(int n) {
    return n + ({ int a[600]; for (int i = 0; i < 600; i++) a[i] = i; a[n]; })
             + ({ char c[5000]; for (int i = 0; i < 5000; i++) c[i] = (char)(i % 100); c[4999 - n]; });
}
static int vla(int n) {
    int before = 3;
    int r = before * ({ int a[n]; for (int i = 0; i < n; i++) a[i] = i + 1; int s = 0; for (int i = 0; i < n; i++) s += a[i]; s; });
    for (int i = 0; i < 3; i++) r += ({ int b[n + i]; b[n + i - 1] = i; if (i == 1) continue; b[n + i - 1]; });
    return r + (int)sizeof(({ int c[n]; c[0] = 1; c[0]; }));
}

int main(void) {
    int a = 1, b = 2;
    /* live temporaries of every kind around the block */
    printf("%d\n", (a + b) * ({ int a = 10, b = 20; a * b; }) - (a - b) * ({ int c[3] = {4, 5, 6}; c[a] + c[b]; }));
    printf("%d\n", ((a << 3) + (b << 2)) - ({ int t = 0; while (t < 7) t++; t; }) * ((b + 5) ^ ({ int u = 3; do u--; while (u); u + 1; })));
    printf("%lld\n", mix(1, ({ int x = 2; x; }), a + 2, ({ long long s = 0; for (int i = 0; i < 5; i++) s += i; s - 6; }),
                         5, ({ int y = 3; ({ int z = y; z + 3; }); })));
    printf("%.1f\n", fmix(({ double d = 1.5; d; }) + 0.5, ({ 3; }), 2.5 * ({ float f = 2.0f; f; }), a + ({ int i = 6; i; })));
    printf("%d %d %d\n", ({ int x = 1; x; }), ({ int x = 2, y = 3; x * y; }), ({ int x[2] = {7, 8}; x[1]; }));
    printf("%d %d\n", fact(6), sum_to(12));
    printf("%d ", find(ga, 4, 3));
    printf("%d ", find(ga, 4, 9));
    printf("%d\n", (int)g);
    printf("%d %d\n", early(2), early(9));
    printf("%d %d %d\n", big_locals(7), vla(4), waiting());

    /* deep nesting */
    printf("%d\n", 1 + ({ int v = 2; v + ({ int v = 3; v * ({ int v = 4; v + ({ int v = 5; v; }) * 2; }); }) - v; }));

    /* conditions, short circuit, selection */
    int n = 0;
    if (({ n++; n > 0; }) && ({ n++; n == 2; }) || ({ n = 100; 1; })) printf("n %d\n", n);
    while (({ int go = n < 6; go; })) n += 2;
    printf("n %d\n", n);
    do n--; while (({ int left = n; left > 2; }));
    for (int i = ({ int s = 1; s; }); ({ int lim = 3; i <= lim; }); i += ({ int step = 1; step; })) printf("i%d ", i);
    printf("n %d\n", n);
    printf("%d\n", ({ a > 5; }) ? ({ 1; }) : ({ int q = a; q + 41; }));
    switch (({ int s = 2; s * 2; })) {
    case 4: printf("four %d\n", ({ int r = 0; switch (r) { case 0: r = 8; break; default: r = 9; } r; })); break;
    default: printf("no\n");
    }
    switch (a + 8) { case 9 ... 0: printf("an empty range\n"); break; default: printf("not in an empty range\n"); }

    /* jumps out of a block that is an operand, also out of a condition */
    int seen = 0;
    for (int i = 0; i < 6; i++) {
        int w = i * 10 + ({ if (i == 1) continue; if (i == 4) break; i; });
        seen = seen * 100 + w;
    }
    printf("%d\n", seen);
    int k = 0;
    while (k < 5) {
        k++;
#ifdef __clang__ /* clang binds these jumps to the inner loop, GCC and cx to the enclosing one (-Wgcc-compat) */
        while (({ if (k == 3) goto left; 0; })) printf("never\n");
        do seen = k; while (({ if (k == 2) goto next; 0; }));
#else
        while (({ if (k == 3) break; 0; })) printf("never\n");
        do seen = k; while (({ if (k == 2) continue; 0; }));
#endif
        printf("k%d ", k);
#ifdef __clang__
    next:;
#endif
    }
#ifdef __clang__
left:;
#endif
    printf("%d %d\n", k, seen);
    for (k = 0; k < 3; k++) {
        int hits = 0;
        for (int j = 0; ({ if (k == 1) goto skip; j < 2; }); j++) hits++;
        printf("h%d ", hits);
    skip:;
    }
    printf("\n");
    printf("%d\n", ({ int i = 0; again: i++; if (i < 4) goto again; i; }) * 3);

    /* assignment targets, subscripts, initializers */
    int arr[5] = {({ int x = 1; x; }), [3] = ({ int y[2] = {3, 4}; y[0] * y[1]; }), a + ({ 9; })};
    arr[({ int i = 1; i; })] = ({ int i = 6; i * 7; });
    arr[2] += ({ arr[2] = 3; int five = 5; five; }) * 0 + ({ int t = 0; for (int i = 0; i < 3; i++) t += arr[i & 1]; t; });
    printf("%d %d %d %d\n", arr[0], arr[1], arr[3], arr[4]);
    int open[] = {({ int x[4] = {1, 2, 3, 4}; x[0] + x[3]; }), 7, ({ long long big = 1; (int)big; }), 11};
    printf("%d %d %d %d %d\n", open[0], open[1], open[2], open[3], (int)(sizeof open / sizeof open[0]));
    struct rec r = {({ 4; }), {{1, ({ short s = 2; s; }), ({ struct { short s; } z = {3}; z.s; })}}};
    printf("%d %d %d %d\n", r.n, r.in.s[0], r.in.s[1], r.in.s[2]);
    *({ int *p = arr; p + 2; }) = 77;
    ({ &r; })->n += ({ int d = 6; d; });
    printf("%d %d\n", arr[2], r.n);
    printf("%d\n", ((int[]){({ int x = 5; x; }), 6, ({ int x = 7; x; })})[({ 2; })]);
    static int counter;
    counter += ({ static int inner = 10; inner++; inner; });
    counter += ({ extern int shared; shared = 4; shared; });
    printf("%d\n", counter);
    return 0;
}
int shared;
