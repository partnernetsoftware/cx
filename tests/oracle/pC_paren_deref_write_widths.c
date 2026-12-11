#include <stdio.h>

#define SET(p, v) (*(p) = (v))

static unsigned char *p8;
static short *p16;
static int *p32;

int main(void) {
    unsigned char bytes[9] = {19, 77, 23, 24, 25, 26, 27, 28, 61};
    short shorts[5] = {219, 777, 223, 224, 261};
    int words[3] = {3219, 7777, 3261};
    p8 = bytes;
    p16 = shorts;
    p32 = words;
    SET(p8, 11);
    SET(p16, -300);
    SET(p32, 70123);
    printf("%u %u %u\n", (unsigned)bytes[0], (unsigned)bytes[1], (unsigned)bytes[8]);
    printf("%d %d %d\n", shorts[0], shorts[1], shorts[4]);
    printf("%d %d %d\n", words[0], words[1], words[2]);
    return 0;
}
