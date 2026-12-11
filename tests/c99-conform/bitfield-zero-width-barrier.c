// covers: C99-6.7.2.1 C99-6.3.1.1
#include <stddef.h>
#include <stdio.h>

struct Frame { unsigned int lo : 3; unsigned int : 0; signed int hi : 4; unsigned char end; };

int main(void) {
    struct Frame f = {6, -3, 9};
    f.hi += 1;
    printf("%zu %zu %d %d %d\n", sizeof f, offsetof(struct Frame, end),
           f.lo, f.hi, f.end);
    return 0;
}
