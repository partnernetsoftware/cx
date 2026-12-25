/* CX extension, not C99: 7.13.1.1p4 allows setjmp only in the forms of pC_setjmp_standard_forms.c. */
/* C99 7.13.2.1: setjmp returns again with few operands waiting: none, one, two, three, of each kind. */
#include <setjmp.h>
#include <stdio.h>
#include <string.h>
/* The result goes to an object with a name first: setjmp in a store to an element, a member or through a pointer is refused
 * (tools/check-setjmp-forms.cx). */
#define STORE(x, v) do { int r_ = (v); x = r_; } while (0)

struct two { long a, b; };
struct big { int v[7]; };

static jmp_buf j;
static volatile int n;
static int one = 1, two = 2, three = 3;
static double half = 0.5, quarter = 0.25;

static int burn(int depth) {
    volatile unsigned char pad[200];
    memset((void *)pad, 0xa5, sizeof pad);
    return depth ? burn(depth - 1) + pad[depth] : pad[0];
}

static int again(void) {
    n++;
    burn(6);
    longjmp(j, n);
    return 0;
}

static int next(int v) { burn(3); return v; }
static double dnext(double v) { burn(3); return v; }
static struct two mk2(long a) { struct two t = {a, a + 1}; burn(3); return t; }
static struct big mkb(int a) { struct big b = {{a, a + 1, a + 2, a + 3, a + 4, a + 5, a + 6}}; burn(3); return b; }

static int f1(int a) { return a * 2; }
static int f2(int a, int b) { return a * 10 + b; }
static int f3(int a, int b, int c) { return a * 100 + b * 10 + c; }
static int f4(int a, int b, int c, int d) { return a * 1000 + b * 100 + c * 10 + d; }
static int f7(int a, int b, int c, int d, int e, int f, int g) {
    return a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 700;
}
static double fd(double a, int b, double c) { return a * 100 + b + c; }
static int s2(struct two t, int b) { return (int)(t.a * 100 + t.b * 10) + b; }
static int sb(struct big t, int b) { return t.v[0] * 100 + t.v[6] * 10 + b; }

static void none(void) {
    static int r;
    n = 0; if (setjmp(j)) r++; if (n < 2) again();
    printf("if %d %d\n", r, n);
    n = 0; if (setjmp(j) == 2) puts("two"); else again();
    n = 0; while (!setjmp(j)) again();
    printf("while %d\n", n);
    n = 0; do { if (n > 2) break; } while (setjmp(j) < 2 && again());
    printf("do %d\n", n);
    n = 0; for (; setjmp(j) < 2;) again();
    printf("for %d\n", n);
    n = 0; for (int i = 0; i < 1; i += setjmp(j) + 1) puts("body");
    n = 0; switch (setjmp(j)) { case 0: again(); case 1: again(); case 2: puts("case 2"); }
    n = 0; setjmp(j); if (n < 2) again();
    n = 0; r = setjmp(j) ? 5 : again();
    printf("cond %d\n", r);
    n = 0; r = !setjmp(j); if (n < 1) again();
    printf("not %d\n", r);
    n = 0; r = (0, setjmp(j)); if (n < 2) again();
    printf("comma %d\n", r);
}

static int returned(void) { return setjmp(j); }

static void few(void) {
    int r;
    n = 0; r = one + setjmp(j); if (n < 2) again();
    printf("1: %d\n", r);
    n = 0; r = next(3) - setjmp(j); if (n < 2) again();
    printf("1: %d\n", r);
    n = 0; r = next(3) * (next(5) - setjmp(j)); if (n < 2) again();
    printf("2: %d\n", r);
    n = 0; r = next(3) * (next(5) - (next(7) << setjmp(j))); if (n < 2) again();
    printf("3: %d\n", r);
    n = 0; r = f1(setjmp(j)); if (n < 2) again();
    printf("f1 %d\n", r);
    n = 0; r = f2(next(one), setjmp(j)); if (n < 2) again();
    printf("f2 %d\n", r);
    n = 0; r = f2(setjmp(j), next(one)); if (n < 2) again();
    printf("f2 %d\n", r);
    n = 0; r = f3(one, next(two), setjmp(j)); if (n < 2) again();
    printf("f3 %d\n", r);
    n = 0; r = f4(one, two, next(three), setjmp(j)); if (n < 2) again();
    printf("f4 %d\n", r);
    n = 0; r = f7(one, two, three, 4, 5, 6, setjmp(j)); if (n < 2) again();
    printf("f7 %d\n", r);
    n = 0; r = f7(one, two, three, 4, 5, setjmp(j), 7); if (n < 2) again();
    printf("f7 %d\n", r);
    printf("ret %d\n", returned());
}

static void doubles(void) {
    double d;
    n = 0; d = half + setjmp(j); if (n < 2) again();
    printf("d1 %g\n", d);
    n = 0; d = dnext(half) * (dnext(quarter) + setjmp(j)); if (n < 2) again();
    printf("d2 %g\n", d);
    n = 0; d = dnext(half) - (dnext(quarter) * (dnext(3) + setjmp(j))); if (n < 2) again();
    printf("d3 %g\n", d);
    n = 0; d = fd(dnext(half), setjmp(j), dnext(quarter)); if (n < 2) again();
    printf("fd %g\n", d);
    float f = 1.5f;
    n = 0; f = f + setjmp(j); if (n < 2) again();
    printf("f %d\n", f > 1);
}

static void records(void) {
    int r, a[4] = {0, 0, 0, 0};
    struct two t = {4, 5}, *p = &t;
    struct big b = {{6, 7, 8, 9, 1, 2, 3}};
    n = 0; r = s2(t, setjmp(j)); if (n < 2) again();
    printf("s2 %d\n", r);
    n = 0; r = s2(mk2(3), setjmp(j)); if (n < 2) again();
    printf("s2 %d\n", r);
    n = 0; r = sb(b, setjmp(j)); if (n < 2) again();
    printf("sb %d\n", r);
    n = 0; r = sb(mkb(2), setjmp(j)); if (n < 2) again();
    printf("sb %d\n", r);
    n = 0; r = (int)mk2(6).b * setjmp(j); if (n < 2) again();
    printf("m %d\n", r);
    n = 0; STORE(a[next(2)], setjmp(j)); if (n < 2) again();
    printf("a %d %d %d %d\n", a[0], a[1], a[2], a[3]);
    n = 0; STORE(p->b, p->b + setjmp(j)); if (n < 2) again();
    printf("p %ld\n", t.b > 4 ? 1L : 0L);
}

int main(void) {
    none();
    few();
    doubles();
    records();
    return 0;
}
