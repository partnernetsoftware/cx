/* spec: C99-7.12
 * The float functions of <math.h>: called, and through pointers.  Those with an exact result are printed in full. */
#include <math.h>
#include <stdio.h>

static void show(float x) {
    if (x != x) printf(" nan");
    else printf(" %.9g", (double)x);
}

/* before any of them is a value */
static void calls(float inf, float nan) {
    show(floorf(-1.5f)); show(ceilf(-1.5f)); show(roundf(-2.5f)); show(truncf(-1.5f)); show(fabsf(-3.25f)); show(sqrtf(2.0f));
    show(fmaxf(1, 2)); show(fminf(1, 2)); show(fmaxf(nan, 3)); show(fminf(4, nan));
    show(fmodf(5.5f, -2.0f)); show(fmodf(-5.5f, 2.0f)); show(fmodf(1e30f, 7.0f)); show(fmodf(1, 0)); show(powf(2, 10)); show(powf(-2, 3));
    show(powf(2, 200)); show(powf(2, -149)); show(powf(2, -160)); show(hypotf(3e30f, 4e30f)); show(expf(100)); show(expf(-200)); show(logf(0)); show(logf(-1));
    printf("\n");
    printf(" %.5g %.5g %.5g %.5g %.5g\n", (double)sinf(1), (double)cosf(1), (double)tanf(1), (double)expf(1), (double)logf(3));
    printf(" %.5g %.5g\n", (double)atan2f(-1, -1), (double)hypotf(1, 1));
    printf("%d %d %d\n", (int)sizeof sinf(1), (int)sizeof(powf(1, 1) + 1), (int)sizeof(sinf(1) + 1.0));
}

typedef float (*One)(float);
typedef float (*Two)(float, float);

static One exact(int k) { return k == 0 ? floorf : k == 1 ? ceilf : k == 2 ? roundf : k == 3 ? truncf : k == 4 ? fabsf : sqrtf; }
static One rounded(int k) { return k == 0 ? sinf : k == 1 ? cosf : k == 2 ? tanf : k == 3 ? expf : logf; }
static Two pairs(int k) { return k == 0 ? fmaxf : k == 1 ? fminf : k == 2 ? fmodf : k == 3 ? powf : k == 4 ? hypotf : atan2f; }
static float (*start)(float) = truncf;

static float apply(float (*f)(float, float), float x, float y) { return f(x, y); }

int main(void) {
    static const float in[] = {0.0f, -0.0f, 0.5f, -0.5f, 0.49999997f, 1.5f, -2.5f, 8388607.5f, -8388609.0f, 16777216.0f, 1e-45f, 1e-38f, 3.4e38f};
    float inf = 1.0f / 0.0f, nan = inf - inf;
    calls(inf, nan);
    int n = sizeof in / sizeof *in;
    for (int i = 0; i < n + 3; i++) {
        float x = i < n ? in[i] : i == n ? inf : i == n + 1 ? -inf : nan;
        for (int k = 0; k < 6; k++) show(exact(k)(x));
        printf("\n");
    }
    for (int k = 0; k < 5; k++) printf(" %.5g %.5g", (double)rounded(k)(0.75f), (double)rounded(k)(2));
    printf("\n");
    for (int k = 0; k < 6; k++) printf(" %.5g", (double)apply(pairs(k), 2.5f, 1.5f));
    printf("\n");
    printf("%g %d %d\n", (double)start(-1.75f), rounded(0) == sinf, pairs(3) == powf);
    return 0;
}
