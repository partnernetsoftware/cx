#include <stdio.h>

/* Floating results through the pointer shapes that once lost their signature in the legacy x86_64
   backend: a global array element, a sum of two, a dereferenced pointer, a cast of void *, and the
   same for float.  The host-function side runs in O-1 (tests/o1-abi-host-caller.c, fr). */
typedef double (*D0)(void);
typedef float (*F0)(void);
static double d0(void) { return 3.75; }
static double d1(void) { return -7.25; }
static float f0(void) { return 1.25f; }
D0 dtab[2];
F0 ftab[1];

int main(void) {
    int i = 1;
    dtab[0] = d0; dtab[1] = d1; ftab[0] = f0;
    D0 p = dtab[0];
    F0 q = ftab[0];
    void *dv = (void *)d1, *fv = (void *)f0;
    double a = dtab[i](), b = dtab[0]() + dtab[1](), c = (*p)(), d = ((D0)dv)();
    float e = ftab[0](), f = (*q)(), h = ((F0)fv)();
    printf("%.2f %.2f %.2f %.2f %.2f %.2f %.2f\n", a, b, c, d, (double)e, (double)f, (double)h);
    return 0;
}
