// covers: C99-6.6
/* The operators of a constant expression bind as those of any other: || && | ^ & == < in this order, in every place that
 * takes one. */
#include <stdio.h>
#if defined(__clang__)
#pragma clang diagnostic ignored "-Wparentheses" /* 3 > 2 > 1 is an error by default in new versions, also with -w */
#endif

enum { ZERO, ONE };
enum {
    AND_OF_EQUAL = 1 == 1 && 2 == 2, AND_OF_LESS = 3 > 2 && 5 > 4, OR_OF_EQUAL = 0 == 1 || 5 == 5,
    OR_OF_AND = 1 || 0 && 0, AND_OF_ONE = 1 && 2 == 1, LESS_IN_EQUAL = 0 == 1 < 2, LESS_FIRST = 2 == 1 < 2,
    LEFT_TO_RIGHT = 3 > 2 > 1, NOT_EQUAL_TWICE = 5 != 5 != 1, CHOICE = 4 == 4 && 8 == 8 ? 7 : 9,
    CHOICE_IN_CHOICE = 1 == 2 || 0 ? 1 : 2 > 1 && 3 == 3 ? 5 : 6, GROUPED = (1 == 1 && 2) == 2
};
enum {
    OR_BITS = 1 | 2 == 2, AND_BITS = 6 & 4 == 4, XOR_BITS = 3 ^ 1 < 2, BITS = 4 | 6 ^ 3 & 5, XOR_FIRST = 1 ^ 3 | 2,
    AND_BEFORE_XOR = 1 ^ 3 & 2, SHIFTED = 1 << 2 == 4 && 9 >> 1 < 5, SUM = 1 + 2 == 3 && 2 * 3 - 1 == 5
};

static int number = sizeof(int) == 4 && sizeof(char) == 1;
static long wide = 5L > 4 && 1ULL << 40 != 0;
static int above = (unsigned)-1 > 0 && -1 < 0, mixed = -1 < 0u || 0 == 1;
static char sized[sizeof(int) == 4 && sizeof(char) == 1 ? 64 : 16];
static unsigned char table[2][1 == 1 && 2 == 2 ? 3 : 2];
struct bits { unsigned field : 4 == 4 && 8 == 8 ? 5 : 3; };

static int pick(int value) {
    switch (value) {
    case 4 == 4 && 8 == 8: return 10;
    case 2 + (0 == 1 || 5 == 5): return 30;
    case 4 | 1 == 1: return 40;
    default: return 20;
    }
}

int main(void) {
    static int kept = 0 == 1 || 5 == 5;
    struct bits b = {31};
    printf("%d %d %d %d %d %d %d %d %d %d %d %d\n", AND_OF_EQUAL, AND_OF_LESS, OR_OF_EQUAL, OR_OF_AND, AND_OF_ONE, LESS_IN_EQUAL,
           LESS_FIRST, LEFT_TO_RIGHT, NOT_EQUAL_TWICE, CHOICE, CHOICE_IN_CHOICE, GROUPED);
    printf("%d %d %d %d %d %d %d %d\n", OR_BITS, AND_BITS, XOR_BITS, BITS, XOR_FIRST, AND_BEFORE_XOR, SHIFTED, SUM);
    printf("%d %ld %d %d %d %d %d\n", number, wide, above, mixed, (int)sizeof sized, (int)sizeof table, kept);
    printf("%d %d %d %d %d\n", (int)b.field, pick(1), pick(3), pick(5), pick(0));
    return 0;
}
