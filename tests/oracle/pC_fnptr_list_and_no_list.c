/* A function with one declaration that lists its parameters and one that does not: calls use the list, whichever comes
   first and whether it stands in a block or not. f(2) passed an int where the function reads a double. */
#include <stdio.h>
#ifdef __clang__
#pragma clang diagnostic ignored "-Wunused-value"
#pragma clang diagnostic ignored "-Wdeprecated-non-prototype"
#endif

int before(double);
int before();
int after();
int inside();
extern int outside();
double half();
static int defined(double a) { return (int)(a * 4); }
static int defined();
static volatile int one = 1;

static int blocks(void) {
    extern int inside(double);
    extern double half(double);
    extern int outside(double);
    int r = (0, inside)(2) + (one ? inside : 0)(3) + (&inside)(4) + (*(0, inside))(5) + inside(6);
    printf("%d %d\n", (0, outside)(2), (one ? outside : 0)(3));
    printf("%d %g %g\n", r, (0, half)(3), half(5));
    { extern int inside(); r = inside(7) + (0, inside)(8); }
    return r;
}

int after(double);

int main(void) {
    printf("%d %d %d\n", before(2), (*before)(3), (0, before)(4));
    printf("%d %d %d\n", after(2), (*after)(3), (0, after)(4));
    printf("%d %d %d\n", defined(2), (*defined)(3), (0, defined)(4));
    printf("%d\n", blocks());
    return 0;
}

int before(double a) { return (int)(a * 2); }
int after(double a) { return (int)(a * 3); }
int inside(double a) { return (int)(a * 5); }
int outside(double a) { return (int)(a * 7); }
double half(double a) { return a / 2; }
