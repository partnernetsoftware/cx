// covers: C99-6.3.1.1 C99-6.7.2.1
#include <stdio.h>

struct Bits { unsigned int low : 3; unsigned int hi : 4; };
int main(void) {
    struct Bits b = { 7u, 0u };
    int a = ++b.low;
    int c = --b.hi;
    int d = b.hi++;
    printf("%d %d %d %d %d\n", a, c, d, b.low, b.hi);
    return 0;
}
