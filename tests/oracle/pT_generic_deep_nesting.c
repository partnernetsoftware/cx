/* C11 6.5.1.1: a selected expression is itself a generic selection, 32 deep. The time to compile must not
 * double with each level, neither for a value, nor for a constant, nor for the default association. */
#include <stdio.h>

#define TWICE(x) _Generic(1, int: _Generic(1u, unsigned: x, default: 0), default: 0)
#define EIGHT(x) TWICE(TWICE(TWICE(TWICE(x))))
#define ALL(x) EIGHT(EIGHT(EIGHT(EIGHT(x))))
#define OTHER(x) _Generic(1, unsigned: 0, default: x)
#define OTHERS(x) OTHER(OTHER(OTHER(OTHER(OTHER(OTHER(OTHER(OTHER(x))))))))

enum { FIXED = ALL(37) };
static double scale = ALL(1.5);
static int cell = 4;
static int *at = ALL(&cell);

int main(void) {
    int value = 9;
    printf("%d %g %d\n", FIXED, scale, *at);
    printf("%d %d\n", ALL(value) + 1, OTHERS(OTHERS(OTHERS(value))) + 2);
    return 0;
}
