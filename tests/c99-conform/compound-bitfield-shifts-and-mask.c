// covers: C99-6.5.16 C99-6.7.2.1 C99-6.5.7
#include <stdio.h>

struct Bits { unsigned int lo : 4; unsigned int value : 5; unsigned int hi : 4; };
static int update(struct Bits *x) {
    int a = (x->value <<= 2);
    int b = (x->value ^= 23u);
    int c = (x->value >>= 1);
    return a * 100 + b * 10 + c;
}

int main(void) {
    struct Bits b = {6u, 13u, 9u};
    int result = update(&b);
    printf("%d %d %d %d\n", result, b.value, b.lo, b.hi);
    return 0;
}
