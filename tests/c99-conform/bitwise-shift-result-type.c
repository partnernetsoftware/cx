// covers: C99-6.5.7 C99-6.5.10 C99-6.5.11 C99-6.5.12
#include <stdint.h>
#include <stdio.h>

static void rotations(uint32_t x, uint32_t y, unsigned n) {
    printf("%u %u %u %u\n", (x >> n) | (x << (32 - n)), (x << n) | (x >> (32 - n)),
           (x >> 7) | (x << 25), (x << 9) | (x >> (32 - 9)));
    /* Different operands, non-complementary counts and tighter binding. */
    printf("%u %u %u\n", (x >> 7) | (y << 25), (x >> 8) | (x << 25),
           (x >> 7) | ((x << 25) & 15U));
}

int main(void) {
    volatile uint64_t top = 0x8000000000000000ULL;
    volatile uint32_t hi = 0x80000000U;
    volatile int zero = 0;
    printf("%d %d %d %d %d %d\n", (int)((top | zero) >> 63),
           (int)((top ^ zero) >> 63), (int)((top & -1) >> 63),
           (int)((hi | zero) >> 31), (int)((hi ^ zero) >> 31), (int)((hi & -1) >> 31));
    for (unsigned n = 1; n < 32; n++) rotations(hi | 0x1234567U, 4, n);
    return 0;
}
