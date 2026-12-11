// covers: C99-6.4.4.2 C99-6.5.3
#include <stdio.h>
#include <stdint.h>
#include <string.h>

static float fs[] = {0x1.000001p0f, -0X1.8P-2F, -0x0p0F};
static double ds[] = {0x1.000001p0, -0x1.8p-2, -0x0p0};
static double gd = -0.25;

int main(void) {
#if defined(__aarch64__)
    if (sizeof(0x1p0l) != sizeof(long double) ||
        sizeof(+0X1.8P-2L) != sizeof(long double)) return 1;
#endif
    volatile float f = -0x1p-2F;
    volatile double d = 0x1p-2;
    float local[] = {0x1p-149f, 0x1p-150F};
    float zf = +fs[2];
    double zd = +ds[2];
    uint32_t sf;
    uint64_t sd;
    memcpy(&sf, &zf, sizeof sf);
    memcpy(&sd, &zd, sizeof sd);
    printf("%d%d%d%d %d%d%d%d%d %d%d%d%d%d%d\n",
           sizeof(0x1p0f) == sizeof(float), sizeof(0X1P0F) == sizeof(float),
           sizeof(0x1p0) == sizeof(double), sizeof(+f) == sizeof(float),
           fs[0] == 1.0f, ds[0] > 1.0, local[0] > 0.0f, local[1] == 0.0f,
           fs[1] == -0.375f && ds[1] == -0.375,
           +f == -0.25f, +d == 0.25, +gd == -0.25, +(gd + d) == 0.0,
           (sf >> 31) == 1u, (sd >> 63) == 1u);
    return 0;
}
