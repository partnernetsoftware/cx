#include <math.h>

static double mix(double a, int n, double b, double c, double d, const int *m,
                  double e, double f, double g, double h) {
    return a + 2*b + 3*c + 4*d + 5*e + 6*f + 7*g + 8*h + n + *m;
}

int main(void) {
    int m = 3;
    double x = mix(sqrt(81), 2, fabs(-2.5), floor(-1.25), ceil(1.25), &m,
                   .5, 1e0, 2.0, 8);
    if (x != 107.5) return 1;
    double y = sqrt(-1.0);
    if (y == y || y < 0.0 || y >= 0.0) return 2;
    if (fabs(-0.0) != 0 || 1.0 / floor(-0.0) >= 0) return 3;
    return 0;
}
