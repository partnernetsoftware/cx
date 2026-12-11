// covers: C99-6.5.7 C99-6.5.10 C99-6.5.11 C99-6.5.12
#include <stdint.h>
#include <stdio.h>

int main(void) {
    volatile uint64_t top = 0x8000000000000000ULL;
    volatile uint32_t hi = 0x80000000U;
    volatile int zero = 0;
    printf("%d %d %d %d %d %d\n", (int)((top | zero) >> 63),
           (int)((top ^ zero) >> 63), (int)((top & -1) >> 63),
           (int)((hi | zero) >> 31), (int)((hi ^ zero) >> 31), (int)((hi & -1) >> 31));
    return 0;
}
