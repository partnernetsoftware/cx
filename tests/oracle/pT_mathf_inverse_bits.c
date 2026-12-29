// covers: C99-7.12
/* The seven float functions. The host may be one unit off, so its last three bits are dropped. */
#include <math.h>
#include <stdio.h>
#include <string.h>

static unsigned bits(float x) { unsigned u; memcpy(&u, &x, 4); return u >> 3; }

int main(void) {
    volatile float x[] = { 0.0f, -0.0f, 1e-30f, 0.0625f, -0.3125f, 0.6875f, -0.9375f, 1.0f };
    volatile float w[] = { 1.5f, -2.25f, 4.0f, 9.0f, -30.0f, 88.0f, 89.5f, 1e30f };
    for (int i = 0; i < 8; i++) {
        printf("%08x %08x %08x %08x", bits(asinf(x[i])), bits(acosf(x[i])), bits(atanf(x[i])), bits(atanf(w[i])));
        printf(" %08x %08x %08x %08x", bits(sinhf(x[i])), bits(coshf(x[i])), bits(tanhf(x[i])), bits(tanhf(w[i])));
        printf(" %08x %08x\n", bits(sinhf(w[i])), bits(coshf(w[i])));
        for (int j = 0; j < 8; j += 3) printf("%08x %08x ", bits(atan2f(x[i], w[j])), bits(atan2f(w[j], x[i])));
        printf("\n");
    }
    return 0;
}
