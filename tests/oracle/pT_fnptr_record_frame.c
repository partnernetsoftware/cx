/* Records passed by value through function pointers keep the caller's copy intact and need no room in the
 * caller's expression frame: a record past half of it, several large ones, nested calls, a sole argument,
 * stack arguments, a variadic pointer and a caller whose own locals nearly fill the frame. */
#include <stdio.h>
#include <stdarg.h>

typedef struct { unsigned char b[2100]; } Big;
typedef struct { int m[256]; } Kilo;
typedef struct { int m[300]; } Large;
typedef struct { char b[3]; } Three;
typedef struct { int a; } Four;

static int big(Big p) { int s = p.b[0] + p.b[1049] * 3 + p.b[2099] * 7; p.b[0] = p.b[1049] = p.b[2099] = 0; return s; }
static int kilos(Kilo p, Kilo q) { int s = p.m[0] + p.m[255] * 3 + q.m[0] * 5 + q.m[255] * 7; p.m[0] = q.m[255] = -1; return s; }
static int stack(int a, Four b, Kilo p, double d, Three t, Kilo q, float f, int z) {
    int s = a + b.a * 2 + p.m[255] * 3 + (int)d * 5 + t.b[2] * 7 + q.m[0] * 11 + (int)f * 13 + z * 17;
    b.a = p.m[255] = t.b[2] = q.m[0] = 0;
    return s;
}
static Large turn(Large p, int k) { for (int i = 0; i < 300; i++) p.m[i] += k; return p; }
static int late(Kilo p, int n, ...) {
    va_list ap;
    int s = p.m[0] + p.m[255];
    va_start(ap, n);
    while (n--) s = s * 3 + va_arg(ap, int);
    va_end(ap);
    p.m[0] = 0;
    return s;
}
static int depth(Kilo p, int n);
static int (*volatile deep)(Kilo, int) = depth;
static int depth(Kilo p, int n) { p.m[n]++; int s = n ? deep(p, n - 1) : 0; return s + p.m[n]; }

static int (*volatile pbig)(Big) = big;
static int (*volatile pkilos)(Kilo, Kilo) = kilos;
static int (*volatile pstack)(int, Four, Kilo, double, Three, Kilo, float, int) = stack;
static int (*volatile plate)(Kilo, int, ...) = late;
static Big gb;
static Kilo gk;

static void turns(Large (*f)(Large, int)) {
    Large l;
    for (int i = 0; i < 300; i++) l.m[i] = i;
    l = f(l, 1);
    l = f(l, f(l, 5).m[7]);
    printf("%d %d\n", l.m[0], l.m[299]);
}

static int full(int k) {
    int v[640];
    for (int i = 0; i < 640; i++) v[i] = i + k;
    int r = pbig(gb) + pkilos(gk, gk) + v[k] + v[639];
    return r + pkilos(gk, gk);
}

int main(void) {
    Big b; Kilo k, q; Three t = {{1, 2, 3}}; Four f = {4};
    for (int i = 0; i < 2100; i++) gb.b[i] = b.b[i] = (unsigned char)(i * 7 + 1);
    for (int i = 0; i < 256; i++) { gk.m[i] = k.m[i] = i + 1; q.m[i] = 1000 - i; }
    printf("%d %d\n", pbig(b), pbig(b));
    printf("%d %d %d\n", b.b[0], b.b[1049], b.b[2099]);
    printf("%d %d\n", pkilos(k, q), pkilos(q, k));
    printf("%d %d %d %d\n", k.m[0], k.m[255], q.m[0], q.m[255]);
    printf("%d %d\n", pstack(1, f, k, 2.5, t, q, 3.5f, 9), pstack(pbig(b), f, q, 1.0, t, k, 2.0f, pkilos(k, k)));
    printf("%d %d %d\n", f.a, t.b[2], q.m[0]);
    turns(turn);
    printf("%d %d %d\n", plate(k, 3, 7, 8, 9), plate(q, 0), k.m[0]);
    printf("%d %d\n", deep(k, 40), k.m[40]);
    printf("%d %d\n", full(3), gk.m[0] + gk.m[255] + gb.b[0]);
    return 0;
}
