// covers: C99-6.3.1.1 C99-6.7.2.1
#include <stdio.h>

struct Bits { signed int neg : 4; unsigned int pos : 4; };
static int narrow(struct Bits b) {
    int order = b.neg < b.pos;
    int mask = ~b.pos;
    return 100 * order + mask + b.neg;
}

int main(void) {
    struct Bits a = {-5, 9u};
    struct Bits b = {4, 2u};
    printf("%d %d\n", narrow(a), narrow(b));
    return 0;
}
