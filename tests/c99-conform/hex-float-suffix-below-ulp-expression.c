// covers: C99-6.4.4.2
#include <stdio.h>

static double delta(double x) { return x - 0x1.8p+1; }

int main(void) {
    double a = delta(0x1.8000002p+1f);
    double b = delta(0x1.8000002p+1);
    printf("%d %d %d %.1f\n", a == 0.0, b == 0x1p-26, b > a, 0X1.8P+1);
    return 0;
}
