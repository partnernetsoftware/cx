#include <stdio.h>
int main(void) {
    unsigned char a[4];
    a[0] = 0; a[1] = 0x3f; a[2] = 0xa5; a[3] = 0x94;
    unsigned long long acc = 0;
    for (int i = 0; i < 4; i++) {
        int sh = (3 - i) * 8;
        acc |= ((unsigned long long)a[i]) << sh;
    }
    unsigned u = 0x80000000u;
    int s31 = 31;
    long neg = -16L;
    int s2 = 2;
    unsigned long long u64 = 1ULL;
    int s63 = 63;
    printf("%llu %u %ld %llu\n", acc, u >> s31, neg >> s2, (u64 << s63) >> s63);
    return 0;
}
