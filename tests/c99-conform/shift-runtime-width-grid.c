// covers: C99-6.5.7
#include <stdint.h>
#include <stdio.h>

int main(void) {
    volatile unsigned p0 = 0, p31 = 31, p32 = 32, p62 = 62, p63 = 63;
    uint32_t a = (uint32_t)1 << p31;
    uint64_t b = (uint64_t)1 << p63;
    int64_t c = (int64_t)1 << p62;
    printf("%d %d %d %d %d %d\n",
           a == UINT32_C(0x80000000), (a >> p31) == 1,
           (b >> p32) == UINT64_C(0x80000000), (b >> p63) == 1,
           (c >> p31) == INT64_C(2147483648), (b >> p0) == b);
    return 0;
}
