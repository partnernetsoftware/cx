#include <stdio.h>

static long double sum = (1.0L / 3.0L) + 1.0L;
long double product = 1e4000L * 1e-3999L, zero;
static long double cancelled = {(1.0L + 1e-19L) - 1.0L,};
static long double tiny = 1e-4930L * 1e-20L;

static void tick(void) {
    static long double n = 4.0L - .5L;
    printf("%.3Lf\n", n++);
}

static void choose(int neg, int x) {
    long double v = neg ? -(long double)x : (long double)x;
    long double a = neg ? v : 1.25;
    long double b = neg ? 2 : v;
    printf("%.2Lf %.2Lf %.2Lf\n", v, a, b);
}

int main(void) {
    long double x = -2.0L;
    printf("%.21Le %.6Le\n", cancelled, tiny);
    printf("%.21Lf %.21Lf %.1Lf\n", sum, product, zero);
    sum *= 3;
    sum -= 2.0;
    sum += .5L;
    sum /= 2;
    printf("%.3Lf %.3Lf\n", sum, --x);
    x += .25L;
    x -= 1;
    x *= -2;
    x /= 4.0L;
    printf("%.3Lf %.3Lf\n", x--, ++zero);
    printf("%.3Lf\n", x);
    tick();
    tick();
    choose(0, 123);
    choose(1, 123);
    return 0;
}
