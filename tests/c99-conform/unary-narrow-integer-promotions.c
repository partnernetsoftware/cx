// covers: C99-6.5.3
#include <stdio.h>

int main(void) {
    signed char sc = -7;
    unsigned char uc = 255;
    short ss = -300;
    unsigned short us = 65535;
    printf("%d %d %d %d %d %d %d %d\n", +sc, -uc, +ss, -us,
           ~uc, ~us, sizeof(~us) == sizeof(int), !uc);
    return 0;
}
