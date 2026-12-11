// covers: C99-6.7.2.2 C99-6.3.1.3
#include <limits.h>
#include <stdio.h>

enum Signal { BACKWARD = -7, FORWARD = 9 };
static unsigned as_unsigned(enum Signal v) { return (unsigned)v; }
static int branch(enum Signal v) {
    return v < 0 && (unsigned)v == UINT_MAX - 6u;
}

int main(void) {
    enum Signal a = BACKWARD;
    enum Signal b = FORWARD;
    printf("%d %d %d %d\n", branch(a), branch(b), as_unsigned(a) == UINT_MAX - 6u, as_unsigned(b) == 9u);
    return 0;
}
