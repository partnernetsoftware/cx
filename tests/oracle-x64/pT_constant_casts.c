/* A constant that a cast has made a float or a double: rounded once, and with the type of the cast in what follows. */
#include <stdio.h>
float f; double d; int *ip;
static double single = (float)0.1, scaled = (float)0.1 * 3, twice = (double)(float)0.1, half = (double)5 / 2, minus = -(double)5 / 2, exact = (double)0.1;
static double named = (__typeof__(f))0.1, sum = (float)16777217LL + 1.0, top = (float)18446744073709551615ULL, once = (float)9007199791611905LL;
static float narrow = (__typeof__(d))0.1, odd = (float)16777217, wide = (float)9007199791611905LL;
static double list[2] = {(float)0.1, (double)1}; static struct { double x; float y; } pair = {(float)0.2, (float)0.3};
int cut = (float)3.9, back = (int)(float)16777217, whole = (int)(double)3; unsigned char small = (double)300 - 100; _Bool truth = (float)0.5;
enum { TWO = (int)(float)2.5 };
int main(void) {
    static double local = (float)0.7; static float other = (double)1 / 3; static int *null = (__typeof__(ip))0;
    printf("%.17g %.17g %.17g %.17g %.17g %.17g\n", single, scaled, twice, half, minus, exact);
    printf("%.17g %.17g %.17g %.17g\n", named, sum, top, once);
    printf("%.9g %.9g %.9g\n", narrow, odd, wide);
    printf("%.17g %.17g %.17g %.9g\n", list[0], list[1], pair.x, pair.y);
    printf("%d %d %d %d %d %d\n", cut, back, whole, small, truth, TWO);
    printf("%.17g %.9g %d\n", local, other, null == 0);
    return 0;
}
