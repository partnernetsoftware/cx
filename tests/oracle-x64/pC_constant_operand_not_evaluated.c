// covers: C99-6.6 C11-6.7.10
/* An operand that && || and ?: do not evaluate may divide by zero. An assertion takes the operators in their order. */
#include <stdio.h>

_Static_assert(sizeof(int) == 4 && sizeof(char) == 1, "and");
_Static_assert(0 == 1 || 5 == 5, "or");
_Static_assert(!(2 == 1 && 0 == 0), "false");
_Static_assert(1 || 1 / 0, "not evaluated");

static int and_zero = 0 && 1 / 0, or_one = 1 || 1 % 0, compared = 0 && 1 / 0 == 2, nested = 1 || (0 && 5u / 0u);
static int first = 1 ? 3 : 1 / 0, second = 0 ? 1 / 0 : 4, shifted = 0 && 1 << 40;
enum { ITEM = 0 && 1 / 0, OTHER = 1 || 1 / 0 };
static char sized[1 || 1 / 0 ? 3 : 5];

int main(void) {
    int right = 0;
    switch (1) { case 1 || 1 / 0: right = 1; }
    printf("%d %d %d %d %d %d %d %d %d %d %d\n", and_zero, or_one, compared, nested, first, second, shifted, ITEM, OTHER,
           (int)sizeof sized, right);
    return 0;
}
