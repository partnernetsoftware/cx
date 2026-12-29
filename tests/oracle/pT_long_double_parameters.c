/* Functions with parameters of type long double: beside others, many, in recursion, with a record, and as double results. */
#include <stdio.h>
typedef struct { int a; long double w; } R;
static long double sum(int a, long double b, double c, long double d) { return a + b * c - d; }
static double low(double x, long double y) { return (double)(y - x); }
static float lowf(float x, long double y) { return (float)(y - x); }
static long double fact(long double n) { return n < 2 ? 1 : n * fact(n - 1); }
static int many(int a, long double b, int c, long double d, int e, long double g, float h, long double i) { return a + (b > d) * 2 + (g == i) * 4 + c * 8 + e * 16 + (h > 1) * 32; }
static long double rec(R r, long double k) { r.w += k; return r.w + r.a; }
int main(void) {
    volatile double x = 1; long double e = (long double)x + 0x1p-52L;
    printf("%a %a\n", (double)sum(3, e, 2.0, 0.5L), low(x, e));
    printf("%a %a\n", (double)lowf(1.0f, e), (double)fact(12));
    printf("%d %d\n", many(1, e, 1, x, 1, e, 2, e), many(0, x, 0, e, 0, x, 0, e));
    R r = {2, 3.5L};
    printf("%a %a %a\n", (double)rec(r, e), (double)r.w, low(3, 4));
    return 0;
}
