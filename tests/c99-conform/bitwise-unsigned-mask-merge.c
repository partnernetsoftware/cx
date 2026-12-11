// covers: C99-6.3.1.3 C99-6.5.7
#include <stdint.h>
#include <stdio.h>

static uint32_t blend(int choose, uint32_t a, uint32_t b) {
    uint32_t mask = UINT32_C(0) - (uint32_t)(choose != 0);
    return (a & mask) | (b & ~mask);
}

int main(void) {
    uint32_t a = blend(-7, UINT32_C(0xfe081803), UINT32_C(0xabcde914));
    uint32_t b = blend(0, UINT32_C(0xfe081803), UINT32_C(0xabcde914));
    printf("%u %u %u %u\n", (unsigned)(a >> 24), (unsigned)(b >> 24),
           (unsigned)(a & 255u), (unsigned)(b & 255u));
    return 0;
}
