#include <stdio.h>

struct S2 { int a, b; };
typedef float FN(double);
struct H { float (*f)(double); };

static float t_s2(struct S2 a) { return (float)(a.a + a.b); }
static float t_d(double a) { return (float)a; }

/* F1: local inline float (*f)(struct S2) + compound-literal call initializer */
static float via_f1(struct S2 x) {
    float (*f)(struct S2) = t_s2;
    return f(x);
}

/* F2: typedef float FN(double); parameter FN *cb + local FN *lcb */
static float call_f2_param(FN *cb, double x) { return cb(x); }
static float call_f2_local(double x) {
    FN *lcb = t_d;
    return lcb(x);
}

/* F3: by-value struct H { float (*f)(double); } + compound-literal call initializer */
static float call_f3(struct H h, double x) { return h.f(x); }

int main(void) {
    float r1 = via_f1((struct S2){11, 3});
    float r2p = call_f2_param(t_d, 5.75);
    float r2l = call_f2_local(6.25);
    float r3 = call_f3((struct H){t_d}, 5.75);
    printf("%.9g %.9g %.9g %.9g\n", (double)r1, (double)r2p, (double)r2l, (double)r3);
    return 0;
}
