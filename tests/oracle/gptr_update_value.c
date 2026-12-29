/* The value of ++ and -- on a float is that of the object: it is rounded to float before a wider type takes it. */
#include <stdio.h>
static float a[3], *g = a, **gg = &g, whole;
static double wide[2], *w = wide;
static struct R { char c; float f, row[2]; } rec, *r;
#define SHOW(object, start) { double x[4]; object = start; x[0] = ++object; object = start; x[1] = --object; \
    object = start; x[2] = object++; x[3] = object--; printf("%s %s: %.17g %.17g %.17g %.17g %.17g\n", #object, #start, \
    x[0], x[1], x[2], x[3], (double)object); }
#define EACH(object) SHOW(object, 16777216.f) SHOW(object, -16777216.f) SHOW(object, 1e10f) SHOW(object, 0.1f) SHOW(object, 2)
static void parameter(float p, float *q) { EACH(p) EACH((*q)) EACH(q[1]) }
int main(void) {
    static float s;
    float l, m[2], *n = m;
    r = &rec;
    EACH((*g)) EACH(g[1]) EACH((*(g + 2))) EACH((**gg)) EACH((*gg)[1]) EACH(whole)
    EACH(rec.f) EACH(r->f) EACH(r->row[1])
    EACH(l) EACH(s) EACH(m[1]) EACH((*n)) EACH(n[1])
    EACH((*w)) EACH(w[1])
    parameter(1, a);
    { double x; *g = 16777216.f; x = ++*g; printf("%.17g", x); *g = -16777216.f; x = --*g; printf(" %.17g", x);
      *n = 16777216.f; x = ++*n; printf(" %.17g", x); **gg = 16777216.f; x = ++**gg; printf(" %.17g\n", x); }
    g = a; printf("%.17g", (double)(*g = 16777216.f, ++*g + 1.0)); printf(" %d\n", ++*g == 16777217.0);
    return 0;
}
