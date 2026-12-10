#include <stdio.h>
#include <stdint.h>
int main(void) {
    unsigned char uc = 300;
    signed char sc = 200;
    unsigned short us = 70000;
    short ss = 40000;
    uint8_t u8 = 300;
    int8_t i8 = 200;
    uint16_t u16 = 70000;
    int16_t i16 = 40000;
    printf("%u %d %u %d %u %d %u %d\n", (unsigned)uc, (int)sc, (unsigned)us, (int)ss, (unsigned)u8, (int)i8, (unsigned)u16, (int)i16);
    printf("%zu %zu %zu %zu %zu %zu %zu %zu\n",
           sizeof(unsigned char), sizeof(signed char), sizeof(unsigned short), sizeof(short),
           sizeof(uint8_t), sizeof(int16_t), sizeof(uint32_t), sizeof(uint64_t));
    return 0;
}
