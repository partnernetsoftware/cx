// covers: C99-6.3.1.1
#include <limits.h>
#include <stdio.h>

static unsigned int choose(int test, signed char small, unsigned int wide) {
    return test ? small : wide;
}

int main(void) {
    signed char x = -3;
    unsigned short y = 4;
    int pick = 1;
    int a = (pick ? x : y) - 2;
    int b = (0 ? x : y) - 2;
    printf("%d %d %d %u\n", a, b, choose(pick, x, 19u) == UINT_MAX - 2u, choose(0, x, 19u));
    return 0;
}
