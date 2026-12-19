#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

static uint64_t f64_bits(double x) {
    uint64_t u = 0;
    memcpy(&u, &x, sizeof u);
    return u;
}

int main(void) {
    static const uint64_t inputs[] = {
        0x0000000000000000ULL, /* +0.0 */
        0x8000000000000000ULL, /* -0.0 */
        0x0000000000000001ULL, /* min subnormal */
        0x3fe0000000000000ULL, /* 0.5 */
        0x3fefffffffffffffULL, /* 1.0 - 1 ulp */
        0x3ff0000000000000ULL, /* 1.0 */
        0x3ff0000000000001ULL, /* 1.0 + 1 ulp */
        0x3ff5555555555555ULL, /* 4/3 - 1 ulp */
        0x4000000000000000ULL, /* 2.0 */
        0x4008000000000000ULL, /* 3.0 */
        0x400921fb54442d18ULL, /* pi */
        0x4330000000000001ULL, /* 2^52 + 1 */
        0x7fefffffffffffffULL, /* DBL_MAX */
        0x3fd0000000000001ULL, /* 0.25 + 1 ulp */
        0x3fe8000000000001ULL, /* 0.75 + 1 ulp */
        0x3ff199999999999aULL, /* 1.1 */
        0x4024000000000001ULL, /* 10.0 + 1 ulp */
        0x0010000000000000ULL, /* DBL_MIN */
    };
    int n = (int)(sizeof(inputs) / sizeof(inputs[0]));
    for (int i = 0; i < n; i++) {
        double x = 0.0;
        memcpy(&x, &inputs[i], sizeof x);
        double y = sqrt(x);
        printf("%02d:%016llx\n", i, (unsigned long long)f64_bits(y));
    }
    return 0;
}
