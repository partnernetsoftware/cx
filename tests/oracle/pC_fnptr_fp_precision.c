#include <stdio.h>

/* Floating results through function pointers keep their exact precision: 1.0/3.0 and a Unix
   timestamp with a fraction (1.8e9 + 0.5), which a float cannot represent, a float callee, and a
   float-to-double widening, each called directly and through a pointer. */
static double third(double x) { return x / 3.0; }
static double stamp(double base) { return base + 0.5; }
static float fthird(float x) { return x / 3.0f; }
static double widen(float x) { return x / 3.0; }

struct Clock { double (*now)(double); };

int main(void) {
    double (*pd)(double) = third;
    float (*pf)(float) = fthird;
    double (*pw)(float) = widen;
    struct Clock c = {stamp};
    double ts = c.now(1.8e9);
    printf("%.17g %.17g %.9g %.17g\n", pd(1.0), ts, (double)pf(2.0f), pw(1.0f));
    printf("%d %d %d %d\n", pd(1.0) == third(1.0), ts == 1800000000.5, pf(2.0f) == fthird(2.0f),
           pw(1.0f) == widen(1.0f));
    return 0;
}
