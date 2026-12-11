#include <stdio.h>

int main(void) {
    char buf[64];
    if (snprintf(buf, sizeof buf, "%zu|%zx", sizeof buf, sizeof buf) != 5) return 1;
    if (puts(buf) < 0 || printf("%d\n", 42) != 3) return 2;
    if (fputs("finish", stdout) < 0 || putchar('\n') < 0) return 3;
    return fflush(stdout) != 0;
}
