// covers: C99-6.3.1.4 C99-6.3.1.8
#include <limits.h>
#include <stdio.h>

int main(void) {
    volatile unsigned long u = ULONG_MAX / 2UL + 1UL;
    volatile long s = -1L;
    volatile double d = 2.0;
    double q = u / d;
    printf("%d %d %d %d\n", q > 0.0, q == d * (u / 4UL),
           s < u, s + 1U == 0L);
    return 0;
}
