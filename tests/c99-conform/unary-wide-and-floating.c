// covers: C99-6.5.3
#include <limits.h>
#include <stdio.h>

int main(void) {
    int i = 12;
    unsigned u = 2;
    long l = 40000L;
    double d = -.25;
    double z = -0.0;
    printf("%d %d %d %d %d %d %d\n", ~i == -13, -u == UINT_MAX - 1u,
           +l == 40000L, -l == -40000L, +d == -.25, -d == .25, !z && !(!d));
    return 0;
}
