// covers: C99-6.3.1.4
#include <stdio.h>

int main(void) {
    volatile float a = -.875f, b = 255.875f;
    volatile double c = 4294967295.75, d = 0x1.0000000000001p63;
    printf("%u %u %u %llu\n", (unsigned)a, (unsigned)(unsigned char)b,
           (unsigned)c, (unsigned long long)d);
    return 0;
}
