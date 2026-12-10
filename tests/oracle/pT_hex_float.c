#include <stdio.h>
#include <string.h>

static double leading = 0X.1ACP12;
static long double wide = 0x1.0000000000000002p0L;

static unsigned long bits(double d) {
    unsigned long n;
    memcpy(&n, &d, sizeof n);
    return n;
}

int main(void) {
    printf("%lx %lx %lx %lx\n", bits(leading), bits(0x1ac.p-12),
           bits(0x1p-1074), bits(0x1.00000000000001p-1075));
    printf("%lx %lx %lx %lx\n", bits(0x1.00000000000008p0),
           bits(0x1.000000000000080000000000000000000001p0),
           bits(0x1.fffffffffffff8p1023), bits(0x1.000001p0f));
    printf("%d %d %d %d\n", wide > 1.0L, 0x1p-16445L > 0.0L,
           0x1p-16446L == 0.0L, 0x1.0000000000000001p0L == 1.0L);
    return 0;
}
