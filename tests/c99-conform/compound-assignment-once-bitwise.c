// covers: C99-6.5.16
#include <stdio.h>
struct Box { unsigned int v; };
static struct Box b = {93};
static int calls;
static struct Box *next(void) { ++calls; return &b; }
int main(void) {
    unsigned int a = (next()->v <<= 2);
    unsigned int c = (next()->v >>= 3);
    unsigned int d = (next()->v &= 31u);
    unsigned int e = (next()->v ^= 32u);
    unsigned int f = (next()->v |= 128u);
    printf("%u %u %u %u %u; %u %d\n", a, c, d, e, f, b.v, calls);
    return 0;
}
