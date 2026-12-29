/* A static array of more than 64 MiB, the limit of an earlier code generator for Windows. */
#include <stdio.h>

static unsigned char buf[65 * 1024 * 1024];

int main(void) {
    buf[0] = 1;
    printf("%u\n", buf[0]);
    return 0;
}
