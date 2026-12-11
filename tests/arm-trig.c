#include <math.h>

static int close_to(double actual, double expected, double tolerance) {
    return fabs(actual - expected) <= tolerance;
}

int main(void) {
    if (!close_to(sin(0.7), 0.644217687237691, 2e-16)) return 1;
    if (!close_to(cos(2.0), -0.4161468365471424, 2e-16)) return 2;
    if (!close_to(sin(4.0), -0.7568024953079282, 2e-16)) return 3;
    if (!close_to(cos(-5.0), 0.28366218546322625, 2e-16)) return 4;
    if (!close_to(cos(1.5707963267948966), 6.123233995736766e-17, 3e-32)) return 5;
    double big = 1.7976931348623157e308;
    if (!close_to(sin(big), 0.004961954789184062, 3e-18)) return 6;
    if (!close_to(cos(big), -0.9999876894265599, 3e-16)) return 7;
    if (1.0 / sin(-0.0) >= 0.0 || cos(-0.0) != 1.0 || sin(1e-300) != 1e-300) return 8;
    double y = sin(1.0 / 0.0);
    if (y == y) return 9;
    return 0;
}
