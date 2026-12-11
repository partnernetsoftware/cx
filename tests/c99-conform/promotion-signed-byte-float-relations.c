// covers: C99-6.3.1.1 C99-6.3.1.4
#include <stdio.h>

static float offset(signed char x, unsigned short y, float delta) { return x + y + delta; }

int main(void) {
    signed char neg = -99;
    unsigned short wide = 400;
    float a = offset(neg, wide, 0x1p-1f);
    double b = (neg / 2) + 0x1p-2;
    printf("%.2f %.2f %d %d\n", a, b, neg < -0x1p+6f, wide > 399.75);
    return 0;
}
