// covers: C99-6.3.1.1 C99-6.5.7
#include <stdio.h>
int main(void) {
    signed char sc = -7;
    unsigned char uc = 241;
    short ss = -300;
    unsigned short us = 60001;
    int a = (uc << 9) + (us >> 5);
    int b = (sc < uc) | ((ss < us) << 1) | ((sc + us > 0) << 2);
    int c = (uc + sc) << 3;
    printf("%d %d %d %d\n", a, b, c, us - uc);
    return 0;
}
