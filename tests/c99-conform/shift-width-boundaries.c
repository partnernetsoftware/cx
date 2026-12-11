// covers: C99-6.5.7 C99-6.3.1.1
#include <stdint.h>
#include <stdio.h>

int main(void) {
    volatile unsigned n = 63;
    volatile uint64_t one = 1;
    volatile uint16_t narrow = 0x8001;
    uint64_t top = one << n;
    uint64_t mix = (top | 6) >> n;
    int promoted = narrow << 1;
    int32_t low = 1;
    printf("%d %d %d %d %d\n", top > INT64_MAX, (int)mix, promoted,
           (int)((top | 6) >> 1 & 7), (low << 30) == 1073741824);
    return 0;
}
