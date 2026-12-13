#include <stdio.h>

const unsigned char ro_pad[80] = {1};
_Alignas(32) int rw32 = 32;
_Alignas(64) int rw64 = 64;
const unsigned char ro_pad2[48] = {2};
_Alignas(64) const int ro64 = 1064;

int main(void) {
    printf("%d %d %d %lu %lu %lu\n",
           rw32, rw64, ro64,
           (unsigned long)&rw32 % 32,
           (unsigned long)&rw64 % 64,
           (unsigned long)&ro64 % 64);
    return 0;
}
