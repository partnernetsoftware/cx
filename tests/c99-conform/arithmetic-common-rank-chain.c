// covers: C99-6.3.1.8 C99-6.5.8
#include <stdio.h>

int main(void) {
    volatile int i = -2;
    volatile unsigned int u = 1U;
    volatile long l = -3L;
    volatile unsigned long ul = 1UL;
    volatile double d = -1.5;
    printf("%d %d %d %d %d\n", i < u, l < u, l < ul,
           i + u > 0, d + (l + u) == -3.5);
    return 0;
}
