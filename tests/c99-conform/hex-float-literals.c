// covers: C99-6.4.4.2
#include <stdio.h>
static double fixed = 0X.8P+3;
int main(void) {
    double a = 0x1.fp+2, b = -0X1.4p-2, c = 0x0.01p+8;
    printf("%.4f %.4f %.4f %.4f\n", a, b, c, fixed);
    return 0;
}
