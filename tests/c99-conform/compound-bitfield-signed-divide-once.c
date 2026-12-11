// covers: C99-6.5.16 C99-6.7.2.1
#include <stdio.h>

struct Bits { unsigned int left : 3; signed int value : 6; unsigned int right : 3; };
static int calls;
static struct Bits *pick(struct Bits *p) { ++calls; return p; }

int main(void) {
    struct Bits b = {5u, -19, 7u};
    int after = (pick(&b)->value /= 4);
    printf("%d %d %d %d %d\n", after, b.value, b.left, b.right, calls);
    return 0;
}
