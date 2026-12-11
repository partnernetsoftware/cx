// covers: C99-6.3.1.2 C99-6.5.13 C99-6.5.14
#include <math.h>
#include <stdio.h>

int main(void) {
    volatile double a = NAN, b = -0.0, c = -2.0;
    int hits = 0;
    int x = (b && (hits += 1)) || (a && (hits += 2));
    int y = (c || (hits += 4)) && (b || (hits += 8));
    int z = (a && b && (hits += 16)) || (c && (hits += 32));
    printf("%d %d %d %d\n", x, y, z, hits);
    return 0;
}
