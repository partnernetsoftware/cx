#include <stdio.h>

static double precedence = 1.5 + 2.5 * 4.0 - 3.0 / 2.0;
static double grouping = (1.5 + 2.5) * -(3.0 - 5.0);
static double mixed = 1 / 2 + 010 + 0.25;
static double cancelled = 16777216.0f + 1.0f - 16777216.0f;
static double promoted = 16777216.0f + 1.0 - 16777216.0f;
static float narrowed = 16777216.0 + 1.0;
static double literal = 1.00000005960464477539062500000001f;
static double underflow = 1.401298464324817e-45f / 2.0f;
static float samples[] = { 2.0f / 8.0f, 33554432.0f + 3.0f - 33554432.0f, -(0.0f + 0.0f) };

int main(void) {
    printf("%.2f %.2f %.2f\n", precedence, grouping, mixed);
    printf("%.0f %.0f %.0f\n", cancelled, promoted, narrowed);
    printf("%.17g %.1g\n", literal, underflow);
    printf("%.2f %.2f %.2f\n", samples[0], samples[1], samples[2]);
    return 0;
}
