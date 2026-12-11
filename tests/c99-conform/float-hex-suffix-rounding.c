// covers: C99-6.4.4.2
#include <stdio.h>

int main(void) {
    float f = 0x1.000001p0f;
    double d = 0x1.000001p0;
    printf("%d %d %d %d %d %d\n", 0x1.8p+1 == 3., 0x1p-4 == .0625,
           f == 1.0f, d > 1.0, sizeof(0x1p0F) == sizeof(float),
           sizeof(0x1p0) == sizeof(double));
    return 0;
}
