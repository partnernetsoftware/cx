/* Negative regression test: 65 MiB static array must still be refused on default backends. */
#include <stdio.h>

static unsigned char buf[65 * 1024 * 1024];

int main(void) {
    buf[0] = 1;
    printf("%u\n", buf[0]);
    return 0;
}
