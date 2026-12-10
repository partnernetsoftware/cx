#include <stdint.h>

#define FLAG (1ULL << 60)

int main(void) {
    if (((FLAG | 4) & ~FLAG) != 4) return 1;
    if (~(1U << 31ULL) != 0x7fffffffU) return 2;
    if (((1ULL << 63) >> 63) != 1) return 3;
    if ((-8 >> 1U) != -4) return 4;
    return 0;
}
