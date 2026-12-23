#include <stdio.h>
#include <math.h>

int main(void) {
    printf("%.1f %.2f %.1f\n", ldexp(1.0, 2), ldexp(1.5, -1), ldexp(-2.0, 3));
    return 0;
}
