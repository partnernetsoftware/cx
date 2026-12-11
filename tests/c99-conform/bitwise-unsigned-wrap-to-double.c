// covers: C99-6.3.1.3 C99-6.3.1.4 C99-6.5.7
#include <stdint.h>
#include <stdio.h>

static double high_half(int v) {
    uint32_t bits = (uint32_t)v;
    uint32_t hi = (bits >> 16) & UINT32_C(0xffff);
    return hi * 0x1p-1;
}

int main(void) {
    double a = high_half(-65537);
    double b = high_half(196611);
    printf("%.1f %.1f %d %u\n", a, b, (int)b, (unsigned)high_half(-1));
    return 0;
}
