// covers: C99-6.3.1.1
#include <limits.h>
#include <stdio.h>

static unsigned int complement(unsigned short val) { return (unsigned int)~val; }

int main(void) {
    unsigned short x = 0, y = 258;
    signed char z = -7;
    printf("%d %d %zu %d %d\n", complement(x) == UINT_MAX, complement(y) == UINT_MAX - 258u,
           sizeof(~y), ~z, (~(unsigned char)1) < 0);
    return 0;
}
