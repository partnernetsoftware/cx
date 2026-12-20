/* Enumerators outside int and unsigned int: gcc gives them long or unsigned long. Tape follows; the frozen
   default backends refuse them by name (CXM-enum-range) instead of truncating to 32 bits. */
#include <stdio.h>

enum Wide { BIG = 0x100000000LL, NEXT, NEG = -1 };
enum Mixed { HIGH = 0x80000000u, MINUS = -2 };

int main(void) {
    enum Wide w = NEXT;
    printf("%lld %lld %lld %d\n", (long long)BIG, (long long)w, (long long)NEG, (int)sizeof(enum Wide));
    printf("%d %d %d\n", HIGH > 0, MINUS < 0, (int)sizeof(enum Mixed));
    return 0;
}
