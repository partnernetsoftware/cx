// covers: CX-L-3
#include <stdio.h>
#include <stdint.h>
#include <string.h>

int main(void) {
    const char *tag = "LP64_OK";
    const char *sub = "PTR64";
    long big = 0x140004a6aL;
    uintptr_t addr = (uintptr_t)tag;
    char buf[128];
    int n = snprintf(buf, sizeof(buf), "%s:%s:%ld", tag, sub, big);
    if (sizeof(long) != 8) return 1;
    if (sizeof(void *) != 8) return 2;
    if ((const char *)addr != tag) return 3;
    if (n <= 0 || strcmp(buf, "LP64_OK:PTR64:5368728170") != 0) return 4;
    printf("%s %s %ld %zu %zu\n", tag, sub, big, sizeof(long), sizeof(void *));
    return 0;
}
