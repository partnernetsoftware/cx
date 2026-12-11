// covers: C99-7.18.4.1 C99-7.18.4.2
#include <stdint.h>
#include <stdio.h>

#if INT8_C(127) != 127 || UINT8_C(255) != 255 || INT16_C(32767) != 32767 || UINT16_C(65535) != 65535
#error wrong narrow constant
#endif
#if INT32_C(2147483647) != 2147483647 || UINT32_C(4294967295) != 4294967295U
#error wrong 32-bit constant
#endif
#if INT64_C(9223372036854775807) != 9223372036854775807LL || UINT64_C(0xffffffffffffffff) != 0xffffffffffffffffULL
#error wrong 64-bit constant
#endif
#if INTMAX_C(9223372036854775807) != INT64_C(9223372036854775807) || UINTMAX_C(01777777777777777777777) != UINT64_C(0xffffffffffffffff)
#error wrong maximum-width constant
#endif

int main(void) {
    printf("%d %d %d %d %d\n", sizeof(INT8_C(1)) == sizeof(int),
           sizeof(INT16_C(1)) == sizeof(int), sizeof(INT32_C(1)) == sizeof(int32_t),
           sizeof(INT64_C(1)) == sizeof(int64_t), sizeof(INTMAX_C(1)) == sizeof(intmax_t));
    printf("%d %d %d %d %d\n", sizeof(UINT8_C(1)) == sizeof(int),
           sizeof(UINT16_C(1)) == sizeof(int), sizeof(UINT32_C(1)) == sizeof(uint32_t),
           sizeof(UINT64_C(1)) == sizeof(uint64_t), sizeof(UINTMAX_C(1)) == sizeof(uintmax_t));
    printf("%d %d %d %d %d\n", INT8_C(0) - 1 < 0, INT16_C(0) - 1 < 0,
           INT32_C(0) - 1 < 0, INT64_C(0) - 1 < 0, INTMAX_C(0) - 1 < 0);
    printf("%d %d %d %d %d\n", UINT8_C(0) - 1 < 0, UINT16_C(0) - 1 < 0,
           UINT32_C(0) - 1 < UINT32_C(1), UINT64_C(0) - 1 < UINT64_C(1),
           UINTMAX_C(0) - 1 < UINTMAX_C(1));
    return 0;
}
