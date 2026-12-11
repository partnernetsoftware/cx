// covers: C99-6.4.4.2
#include <stdio.h>

int main(void) {
    double near_one = 1.0000000000000002e+000;
    double rounded = 1.0000000000000001E-000;
    double low = 5e-324;
    double high = 1.7976931348623157e+308;
    printf("%d %d %d %d %d\n", near_one > 1.0, rounded == 1.0,
           low == 0x1p-1074 && low > 0.0, high == 0x1.fffffffffffffp1023,
           .125E+01 == 1.25);
    return 0;
}
