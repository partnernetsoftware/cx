#include <math.h>
#include <stdio.h>

static float global = -0x1.8p-2f;
static double scale = .5e+1;

static float narrow(double x) { return x; }
static double widen(float x) { return x; }

int main(void) {
    float edge = 16777216.f;
    float row[3] = {0x1p0f, 1.5, 2};
    float *p = &row[1];
    row[2] += 1;
    *p = -2.25;
    global *= 2;
    scale += global;
    double mixed = row[0] < 0 ? 2.0 : row[2];
    double negzero = -0.0;
    printf("%.2f %.2f %.2f %.2f\n", *p, row[2], global, scale);
    unsigned long long high = 1ULL << 63;
    double converted = (double)high;
    printf("%d %d %d %d %.1f\n", converted == 0x1p63, (unsigned long long)converted == high,
           signbit(negzero) != 0, isnan(sqrt(-1.0)) != 0, negzero);
    int one_past = 16777217;
    printf("%.0f %.0f %.0f %.0f\n", (edge + 1) - edge,
           widen(one_past), narrow(16777219.0), mixed);
    printf("%d %d %.2f %.2f\n", !negzero, edge == one_past,
           sqrt(25), sqrt(2.25));
    return 0;
}
