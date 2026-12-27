/* GCC constant initializers and glibc domain errors need not use the same
 * NaN sign. Compare object representations, not NaN equality or spelling. */
#include <math.h>
#include <stdio.h>
#include <string.h>

static void bits(double x) {
    unsigned long long u;
    memcpy(&u, &x, 8);
    printf("%016llx\n", u);
}

static double invalid[] = {0.0 / 0.0, -(0.0 / 0.0), -0.0 / 0.0, 0.0 / -0.0,
    INFINITY - INFINITY, -INFINITY + INFINITY, 0.0 * INFINITY, INFINITY / INFINITY};
static float single = 0.0f / 0.0f;
static double more[] = {-INFINITY * 0.0, INFINITY / -INFINITY, -0.0 / -0.0,
    -(0.0 / 0.0) + 1.0, 1.0 / -(0.0 / 0.0), 0x1p-1074, 0x1p-1022};

int main(void) {
    static double local = 0.0 / 0.0;
    volatile double m = -1.0, z = 0.0, i = INFINITY;
    for (int k = 0; k < 8; k++) bits(invalid[k]);
    bits(single); bits(local);
    for (int k = 0; k < 7; k++) bits(more[k]);
    bits(z / z); bits(i - i); bits(i * z);
    bits(sqrt(m)); bits(log(m)); bits(fmod(m, z)); bits(pow(m, 0.5));
    bits(sin(i)); bits(sin(-i)); bits(cos(i));
    bits(fmod(-invalid[0], m)); bits(fmod(m, invalid[0]));
    bits(fmod(i, m)); bits(fmod(m, -z));
    bits(logf(m)); bits(fmodf(m, z)); bits(powf(m, 0.5f)); bits(sinf(i));
    bits(fmod(-z, m)); bits(pow(m, 3.0)); bits(log(1.0));
    return 0;
}
