// covers: C99-6.5.8 C99-6.5.9 C99-F.8.3
#include <stdio.h>
#include <math.h>

static int unordered_bits(double x, double y) {
    return (x == y) + 2 * (x != y) + 4 * (x < y) + 8 * (x <= y) + 16 * (x > y) + 32 * (x >= y);
}
int main(void) {
    volatile float f = NAN;
    volatile double d = NAN, inf = INFINITY, z = -0.0;
    printf("%d %d %d %d %d\n", unordered_bits(f, 1.0), unordered_bits(1.0, d),
           unordered_bits(-inf, inf), unordered_bits(z, 0.0), !!signbit(z));
    return 0;
}
