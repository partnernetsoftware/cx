#include <stdio.h>

/* Plain (non-variadic) function pointers returning float/double across struct members,
 * pointer-to-struct (->), globals, locals, and arrays. */
static double d_mul(int a, double b) { return (double)a * b + 0.5; }
static float f_add(int a, float b) { return (float)a + b + 0.25f; }
static double d_sub(int a, double b) { return (double)a - b - 0.125; }

struct PlainOps {
    double (*fd)(int, double);
    float (*ff)(int, float);
};

static double (*g_fd)(int, double) = d_mul;
static float (*g_ff)(int, float) = f_add;

int main(void) {
    struct PlainOps ops = { d_mul, f_add };
    struct PlainOps *po = &ops;
    double (*l_fd)(int, double) = d_sub;
    float (*l_ff)(int, float) = f_add;
    double (*arr[2])(int, double) = { d_mul, d_sub };

    double r1 = ops.fd(3, 1.5) + po->ff(2, 0.5f);
    double r2 = g_fd(2, 2.5) + g_ff(1, 0.25f);
    double r3 = l_fd(5, 1.25) * 2.0 + l_ff(1, 0.5f);
    double r4 = arr[0](2, 1.25) - arr[1](4, 0.5);
    double r5 = ops.fd(3, 1) + po->ff(2, 0.5);
    double r6 = g_fd(2, 2) + l_fd(5, 1);
    printf("%.3f %.3f %.3f %.3f %.3f %.3f\n", r1, r2, r3, r4, r5, r6);
    return 0;
}
