// covers: C99-6.5.16.2
#include <stdio.h>
int main(void) {
    long x = 4294967295L;
    x += 1;
    if (x != 4294967296L) return 1;
    long d = 1;
    x += d;
    if (x != 4294967297L) return 2;
    long z = 0;
    z -= 1;
    if (z != -1L) return 3;
    z -= d;
    if (z != -2L) return 4;
    unsigned long u = 4294967295UL;
    u += 1;
    if (u != 4294967296UL) return 5;
    printf("%ld %ld %lu\n", x, z, u);
    return 0;
}
