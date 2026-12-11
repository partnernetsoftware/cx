// covers: C99-6.4.5
#include <stdio.h>

static const char raw[] = "\x41" "B\1019\000" "Z";
int main(void) {
    printf("%zu %u %u %u %u %u %u %u\n", sizeof raw,
           (unsigned)(unsigned char)raw[0], (unsigned)(unsigned char)raw[1],
           (unsigned)(unsigned char)raw[2], (unsigned)(unsigned char)raw[3],
           (unsigned)(unsigned char)raw[4], (unsigned)(unsigned char)raw[5],
           (unsigned)(unsigned char)raw[6]);
    return 0;
}
