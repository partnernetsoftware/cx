/* Keep this control in the native differential lane: on x86 glibc 2.35
 * the shared and static libm versions use opposite signs for acos(-2). */
#include <math.h>
#include <stdio.h>
#include <string.h>

static void bits(double x) {
    unsigned long long u;
    memcpy(&u, &x, 8);
    printf("%016llx\n", u);
}

int main(void) {
    volatile double x = 2.0;
    bits(acos(-x)); bits(acos(x)); bits(asin(-x)); bits(asin(x));
    return 0;
}
