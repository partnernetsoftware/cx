// covers: C99-6.3.1.1 C99-6.3.1.3 C99-6.5.4
#include <stdint.h>
#include <stdio.h>

int main(void) {
    volatile int32_t neg = -129;
    volatile uint64_t wide = UINT64_C(0x123456789abcdeff);
    uint8_t a = (uint8_t)neg;
    uint16_t b = (uint16_t)wide;
    int16_t c = (int16_t)(wide & UINT64_C(0x7fff));
    int64_t d = (int64_t)(int8_t)-127;
    uint64_t e = (uint64_t)d;
    printf("%u %u %d %d %d\n", (unsigned)a, (unsigned)b, (int)c,
           d == -127, e == UINT64_MAX - 126);
    return 0;
}
