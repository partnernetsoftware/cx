#include <stdio.h>

/* LP64 64-bit unsigned long bitfield (sizeof(long) == 8 on all cx targets;
 * no native Windows LLP64 reference exists for 57-bit long bitfields). */
struct Wide {
    unsigned long lo : 7;
    unsigned long hi : 57;
};

int main(void) {
    struct Wide wide = {93, 72057594037927953UL};
    wide.hi += 9UL;
    printf("%zu %lu %lu\n", sizeof(struct Wide), (unsigned long)wide.lo, (unsigned long)wide.hi);
    return 0;
}
