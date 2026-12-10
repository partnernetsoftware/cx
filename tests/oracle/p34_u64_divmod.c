#include <stdio.h>
#include <stdint.h>

int main(void) {
    unsigned long maxu = ~0UL;
    unsigned long base10 = 10UL;
    unsigned long base16 = 16UL;
    unsigned long q10 = maxu / base10;
    unsigned long r10 = maxu % base10;
    unsigned long q16 = maxu / base16;
    unsigned long r16 = maxu % base16;
    uint64_t big = 10000000000000000000ULL;
    uint64_t d = 7ULL;
    uint64_t q7 = big / d;
    uint64_t r7 = big % d;
    printf("%lu %lu %lu %lu %llu %llu\n", q10, r10, q16, r16, (unsigned long long)q7, (unsigned long long)r7);
    return 0;
}
