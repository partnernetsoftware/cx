// covers: C99-F.3 C99-6.5.8 C99-6.5.9
#include <stdio.h>
#include <string.h>

int main(void) {
    volatile float f = -0.0f;
    double x = f;
    double y = +0.0;
    printf("%d %d %d %d %d\n", x == y, x < y, x > y, !!x,
           memcmp(&x, &y, sizeof x) != 0);
    return 0;
}
