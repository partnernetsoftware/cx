// covers: C99-6.3.1.8 C99-6.5.8 C99-6.5.15
#include <stdint.h>
#include <stdio.h>

int main(void) {
    volatile uint32_t u = UINT32_C(16777217);
    volatile float f = 16777216.0f;
    volatile double d = 16777217.0;
    volatile int choose = 1;
    double a = choose ? u : f;
    double b = choose ? u : d;
    printf("%d %d %d %d %d\n", u == f, u == d, a < d, b == d, (double)u > f);
    return 0;
}
