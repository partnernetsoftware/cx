#include <inttypes.h>
#include <stdio.h>

#if __has_include(<inttypes.h>) != 1
#error inttypes header not discoverable
#endif

int main(void) {
    uint8_t bytes[3] = {9, 0, 7};
    uint16_t halves[3] = {5, 0, 3};
    int32_t read32 = 0;
    uint64_t read64 = 0;
    intmax_t readmax = 0;
    int scanned = sscanf("255 65535 -170001 123456789abcdef0 -4294967297",
                         "%" SCNu8 " %" SCNu16 " %" SCNd32 " %" SCNx64 " %" SCNdMAX,
                         &bytes[1], &halves[1], &read32, &read64, &readmax);
    if (scanned != 5 || bytes[0] != 9 || bytes[1] != 255 || bytes[2] != 7 ||
        halves[0] != 5 || halves[1] != 65535 || halves[2] != 3 || read32 != -170001 ||
        read64 != UINT64_C(0x123456789abcdef0) || readmax != -INT64_C(4294967297)) return 1;
    int8_t small = -17;
    int16_t medium = -17001;
    int32_t large = -170001;
    int64_t wide = -INT64_C(4294967297);
    intptr_t sp = -INT64_C(7000000001);
    uintptr_t up = UINT64_C(1099511627777);
    char buf[160];
    int n = snprintf(buf, sizeof(buf), "%" PRIu8 " %" PRIu16 " %" PRIu32 " %" PRIu64
                     " %" PRIx32 " %" PRIx64,
                     (uint8_t)255, (uint16_t)65535, UINT32_MAX, UINT64_MAX,
                     (uint32_t)0x89abcdefU, UINT64_C(0x123456789abcdef0));
    printf("%" PRId8 " %" PRId16 " %" PRId32 " %" PRId64 "\n", small, medium, large, wide);
    printf("%d %s\n", n, buf);
    printf("%" PRIdPTR " %" PRIuPTR " %" PRIxPTR " %" PRIdMAX " %" PRIdMAX "\n",
           sp, up, up, imaxabs(wide), imaxabs(0));
    return 0;
}
