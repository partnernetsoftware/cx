#include <stdio.h>
#include <stdint.h>

/* Family A + P0-D: unified implicit scalar conversion across assignment,
 * compound assignment, return, init, aggregate init, *p=, member, array,
 * chained/comma/for/ternary, and double -> uint64_t (> 2^63) via *p/member/array. */

struct S { int i; long l; uint64_t u; };
static int g_i;
static double g_d = 7.5;

static int ret_d(double x) { return x; }
static int ret_c(void) { return 3.75; }
static long ret_f(float f) { return f * 2; }

int main(void) {
    double d = 7.5;
    float f = 3.75f;
    int a = 0, b;
    long l;
    unsigned char c;
    struct S s;
    int v[2];
    int *p = v;

    a = d;
    b = d + 1;
    g_i = g_d;
    l = d;
    c = f;
    s.i = d;
    s.l = d;
    v[1] = d;
    *p = d;
    int n = d;
    int e = (int)d;
    struct S t = { d, d, 0 };
    int w[2] = { d, f };

    printf("base: a=%d b=%d g=%d l=%ld c=%d si=%d sl=%ld v1=%d p=%d init=%d cast=%d ",
           a, b, g_i, l, c, s.i, s.l, v[1], v[0], n, e);
    printf("agg=%d,%ld,%d,%d ret=%d,%d,%ld ",
           t.i, t.l, w[0], w[1], ret_d(d), ret_c(), ret_f(f));

    a = 10; a += d;
    b = 10; b *= 1.5;
    int q = (a = 2.9);
    for (b = 0.9; b < 1; b++) {}
    printf("ops: add=%d mul=%d chain=%d for=%d\n", a, b, q, b);

    /* uint64_t > 2^63 via *p, member, and array (checks RCX preservation). */
    double big = 9223372036854777856.0; /* 2^63 + 2048 */
    uint64_t uarr[2] = { 0, 0 };
    uint64_t *up = uarr;
    uint64_t r1 = (*up = big);
    uint64_t r2 = (s.u = big);
    uint64_t r3 = (uarr[1] = big);
    printf("u64: %llu %llu %llu %llu %llu %llu\n",
           (unsigned long long)r1, (unsigned long long)uarr[0],
           (unsigned long long)r2, (unsigned long long)s.u,
           (unsigned long long)r3, (unsigned long long)uarr[1]);
    return 0;
}
