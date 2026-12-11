// covers: C99-6.3.1.1 C99-6.7.2.1
#include <stdio.h>

struct Bits { unsigned narrow:5; signed neg:7; unsigned :0; unsigned wide:31; unsigned keep:1; };
int main(void) {
    struct Bits s = {31, -19, 2147483647U, 1};
    unsigned old = s.narrow++;
    s.wide += 2U;
    s.neg -= 5;
    printf("%u %u %d %u %u %u\n", old, (unsigned)s.narrow, (int)s.neg,
           (unsigned)s.wide, (unsigned)s.keep, (unsigned)(s.narrow - 1 < 0));
    return 0;
}
