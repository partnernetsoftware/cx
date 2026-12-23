/* Regression test: 63 MiB static array works on win/x86_64 and win/arm64 default backends (64 MiB limit). */
#include <stdio.h>

static unsigned char buf[63 * 1024 * 1024];

int main(void) {
    buf[0] = 0x5a;
    buf[sizeof(buf) - 1] = 0xa5;
    if (buf[0] != 0x5a || buf[sizeof(buf) - 1] != 0xa5 || buf[sizeof(buf) / 2] != 0) {
        fprintf(stderr, "FAIL %u %u %u\n", buf[0], buf[sizeof(buf) / 2], buf[sizeof(buf) - 1]);
        return 1;
    }
    printf("WIN_STATIC_63M PASS cases=1 first=0x%02x last=0x%02x\n", buf[0], buf[sizeof(buf) - 1]);
    return 0;
}
