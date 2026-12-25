/* C11 6.5.1.1: _Generic selects a function by the type of the control and the call goes to it, as <tgmath.h> does. */
#include <stdio.h>
static float ff(float x) { return x + 0.5f; }
static double fd(double x) { return x * 4; }
static int fi(int x) { return x - 7; }
static long fl(long x) { return x + 100; }
static long long fll(long long x) { return x + 200; }
#define HALF(x) _Generic((x), float: ff, default: fd)(x)
#define PICK(x) _Generic((x), int: fi, long: fl, long long: fll, float: ff, default: fd)(x)
int main(void) {
    float a = 1.5f;
    double b = 2.25;
    int i = 9;
    long l = 5;
    long long ll = 6;
    float v[2] = {3.5f, 4.5f};
    struct { float f; double d; } s = {5.5f, 6.5}, *p = &s;
    printf("%g %g %g %g\n", HALF(a), HALF(b), HALF(v[1]), HALF(*v));
    printf("%g %g %g %g\n", HALF(s.f), HALF(s.d), HALF(p->f), HALF(p->d));
    printf("%d %ld %lld %g %g\n", PICK(i), PICK(l), PICK(ll), PICK(a), PICK(b));
    printf("%g %g %g\n", HALF(a + a), HALF(a + b), HALF((float)b));
    printf("%g %g\n", HALF(HALF(a)), PICK(PICK(b)));
    return 0;
}
