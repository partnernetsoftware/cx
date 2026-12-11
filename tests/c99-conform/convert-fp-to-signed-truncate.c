// covers: C99-6.3.1.4
#include <stdio.h>

int main(void) {
    volatile float a = -3.875f, b = 6.75f;
    volatile double c = -2147483648.75, d = 2147483647.75;
    printf("%d %d %d %d %lld\n", (int)a, (short)b, (int)c, (int)d,
           (long long)(a - 4294967296.0));
    return 0;
}
