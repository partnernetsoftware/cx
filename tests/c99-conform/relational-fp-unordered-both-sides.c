// covers: C99-6.5.8 C99-6.5.9
#include <math.h>
#include <stdio.h>

static int order(double x, double y) {
    return (x < y) | ((x <= y) << 1) | ((x > y) << 2) |
           ((x >= y) << 3) | ((x == y) << 4) | ((x != y) << 5);
}
int main(void) {
    volatile float quiet = NAN, fzero = -0.0f;
    volatile double plus = 0.0, inf = INFINITY;
    printf("%d %d %d %d %d %d\n", order(quiet, plus), order(plus, quiet),
           order(quiet, quiet), order(fzero, plus), order(plus, inf), order(inf, plus));
    return 0;
}
