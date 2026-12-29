/* C99 7.1.4p1: nexttoward and nexttowardf are functions also where a macro could hide them, and their addresses are taken. */
#include <float.h>
#include <math.h>
#include <stdio.h>

/* less than one step of double where long double can tell it, else one step; the results are the same */
#if LDBL_MANT_DIG == 53
#define UP 0x1p-52L
#define DOWN 0x1p-53L
#else
#define UP 0x1p-60L
#define DOWN 0x1p-60L
#endif

static double (*const at[])(double, long double) = {nexttoward, &nexttoward};
static float (*const atf[])(float, long double) = {nexttowardf, &nexttowardf};
static double through(double (*f)(double, long double), double x, long double y) { return f(x, y); }

int main(void) {
    volatile double x = 1;
    long double above = (long double)x + UP, below = (long double)x - DOWN;
    double (*volatile p)(double, long double) = nexttoward;
    float (*volatile q)(float, long double) = nexttowardf;
    printf("%a %a %a\n", p(x, above), p(x, below), p(x, x));
    printf("%a %a %a\n", (double)q(x, above), (double)q(x, below), (double)q(x, x));
    for (int i = 0; i < 2; i++) printf("%a %a\n", at[i](x, above), (double)(*atf[i])(x, below));
    printf("%a %d %d\n", through(nexttoward, -x, -above), at[0] == nexttoward, atf[0] == nexttowardf);
    return 0;
}
