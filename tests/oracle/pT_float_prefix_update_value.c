/* The value of ++x and --x is the value of the float object after the update
 * (C99 6.5.3.1p2), rounded to float, whatever holds the object. */
#include <stdio.h>

struct box { char c; float f; };
static float global = 1e10f;
float external = 0.1f;
static struct box boxed = { 1, 3e9f };

static double widen(float *p) { return ++*p; }
static float next(float *p) { return --*p; }

int main(void) {
    float local = 0.001f, array[2] = { 1, 16777216.0f }, *p = array;
    static float kept = 1e10f;
    struct box b = { 1, 0.1f }, *q = &b;
    double d = --local;
    printf("%.17g %.17g\n", d, local);
    d = ++global; printf("%.17g %.17g\n", d, global);
    d = ++external; printf("%.17g %.17g\n", d, external);
    d = --boxed.f; printf("%.17g %.17g\n", d, boxed.f);
    d = ++array[1]; printf("%.17g %.17g\n", d, array[1]);
    d = ++kept; printf("%.17g %.17g\n", d, kept);
    d = ++q->f; printf("%.17g %.17g\n", d, b.f);
    d = ++*++p; printf("%.17g %.17g\n", d, *p);
    b.f = 0.1f; d = widen(&b.f); printf("%.17g %.17g\n", d, b.f);
    b.f = 1e10f; d = next(&b.f); printf("%.17g %.17g\n", d, b.f);
    b.f = 1e10f; printf("%d\n", ++b.f == 1e10f); printf("%.17g\n", (--b.f) * 1.0);
    b.f = 0.5f; d = b.f++; printf("%.17g %.17g\n", d, b.f);
    return 0;
}
