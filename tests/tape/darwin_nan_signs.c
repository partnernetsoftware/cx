/* The sign of the NaN of asin, acos and fmod outside their domain.  C leaves it open; on macOS cx gives the one of its
 * library, which differs between the processors.  Elsewhere the program only prints the same lines.  Run by check-darwin-run. */
#include <math.h>
#include <stdio.h>
#include <string.h>

static void sign(const char *name, double x, int x86, int arm) {
    unsigned long long u;
    memcpy(&u, &x, 8);
    int minus = (int)(u >> 63);
#if defined(__APPLE__) && defined(__x86_64__)
    int want = x86;
#elif defined(__APPLE__)
    int want = arm;
#else
    int want = minus;
#endif
    printf("%s %s\n", name, x == x ? "no NaN" : minus == want ? "ok" : "other sign");
}

int main(void) {
    volatile double two = 2.0, zero = 0.0;
    sign("asin(-2)", asin(-two), 0, 1);
    sign("asin(2)", asin(two), 1, 0);
    sign("acos(-2)", acos(-two), 1, 0);
    sign("acos(2)", acos(two), 1, 0);
    sign("fmod(2, 0)", fmod(two, zero), 0, 0);
    return 0;
}
