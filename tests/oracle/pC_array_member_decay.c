#include <stdio.h>
#include <string.h>

struct Inner { unsigned char arr[14]; unsigned short levels[3]; };
struct Outer { struct Inner inner; long guard; };

int main(void) {
    struct { unsigned char type[14]; long guard; } addr;
    struct Outer s;
    struct Outer *p = &s;
    addr.guard = 17;
    s.guard = 23;
    memcpy(addr.type, "hash", 5);
    unsigned char *dst;
    dst = s.inner.arr;
    unsigned short *levels = p->inner.levels + 1;
    *levels = 501;
    if (p->inner.levels[1] != 501) return 3;
    memcpy(dst, addr.type, 5);
    memcpy(p->inner.arr + 4, "tag", 4);
    if (addr.guard != 17 || s.guard != 23) return 1;
    if (p->inner.arr[7] != 0 || dst + 4 != p->inner.arr + 4) return 2;
    printf("%s %s\n", addr.type, s.inner.arr);
    return 0;
}
