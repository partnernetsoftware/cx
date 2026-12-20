/* Enumerators from 2^31 to 2^32 - 1 are unsigned int, as gcc types them (used by vm.a64 and ctr.ctsec). */
#include <stdio.h>
#include <stdint.h>

enum Bits { TOP = 0x80000000u, ALL = 0xffffffffu, LOW = 5 };

static const char *name(unsigned v) {
    switch (v) {
    case TOP: return "TOP";
    case ALL: return "ALL";
    case LOW: return "LOW";
    default: return "?";
    }
}

int main(void) {
    enum Bits b = TOP;
    uint64_t wide = (uint64_t)TOP, all = ALL;
    printf("%d %d %d\n", TOP > 0, ALL > 0, b == TOP);
    printf("%llu %llu %d\n", (unsigned long long)wide, (unsigned long long)all, wide == 0x80000000ull);
    printf("%s %s %s\n", name(TOP), name(ALL), name(LOW));
    printf("%d %d\n", (int)sizeof(enum Bits), (int)sizeof b);
    return 0;
}
