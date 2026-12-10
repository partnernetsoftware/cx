#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint32_t max = (uint32_t)-1;
    uint32_t high = max / 2 + 3;
    long add = max + 2;
    long sub = 0 - high;
    long mul = max * 2;
    long neg = -max;
    long invert = ~max;
    printf("wrap %ld %ld %ld %ld %ld\n", add, sub, mul, neg, invert);
    printf("division %u %u %u %u\n", high / -2, high % -2, (0 - high) / 2, (max + 2) / 2);
    printf("literal %u %u %u\n", 0xffffffff / -2, 4294967295u % -2, (4294967295u + 2) / (1 + 1));
    printf("mixed %ld %ld %lu %d\n", high / -2L, high % -2L, (unsigned long)-1 / high, (unsigned short)65535 / -2);
    return 0;
}
