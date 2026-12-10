#include <stdio.h>

typedef float Float;
static float global = 12.34f;
struct Field { float f; };

static float identity(float f) { return f; }
static float returned(double x) { return x; }
static double two_steps(float a, float b) { return (a + b) - a; }
static void mix(int choose, float x) {
    printf("%.0f %.0f\n", (choose ? x : 16777217) - 16777216.0f,
           (choose ? 16777217.0 : x) - 16777216.0f);
}

int main(void) {
    Float other = 56.78f;
    float edge = 16777216.0f;
    float a[] = {16777217.0, 16777219};
    struct Field s = {16777217.0};
    printf("%.6f %.6f %.6f %.6f\n", global + other, global - other, global * other, global / other);
    other = 56.78f;
    other *= global;
    global += 56.78;
    s.f += 1.0f;
    printf("%.6f %.6f %.0f\n", other, global, s.f);
    printf("%.0f %.0f %.0f %.0f %.0f %d\n", two_steps(edge, 1), (double)edge + 1.0 - edge,
           identity(16777217), returned(16777219.0), (float)16777217.0, edge == 16777217);
    printf("%.0f %.0f %.1e %.1e\n", a[0], a[1], 1e-45f / 2.0f, 1e38f * 4.0f);
    mix(0, edge);
    mix(1, edge);
    return 0;
}
