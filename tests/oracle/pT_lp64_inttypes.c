#include <inttypes.h>
#include <stdio.h>

#if __has_include(<inttypes.h>) != 1
#error inttypes header not discoverable
#endif

int main(void) {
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
