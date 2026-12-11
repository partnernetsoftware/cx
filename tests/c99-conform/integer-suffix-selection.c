// covers: C99-6.4.4.1 C99-6.3.1.8
#include <stdio.h>

int main(void) {
    printf("%d %d %d %d %d %d %d\n", 2147483648 > -1,
           0x80000000 > -1, 020000000000 > -1,
           1U > -1, 1L > -1, 1LL > -1, 1ULL > -1);
    printf("%d %d %d %d\n", (int)sizeof(0xffffffff), (int)sizeof(4294967295),
           (int)sizeof(0x100000001UL), (int)(18446744073709551615ULL >> 63));
    return 0;
}
