// covers: C99-7.9
#ifdef __has_include
#if !__has_include(<iso646.h>)
#error iso646.h is not discoverable
#endif
#endif
#include <iso646.h>
#include <stdio.h>

int main(void) {
    unsigned a = 12, b = 10;
    unsigned c = a;
    c and_eq b;
    unsigned d = a;
    d or_eq b;
    unsigned e = a;
    e xor_eq b;
    int calls = 0;
    int both = 0 and ++calls;
    int either = 1 or ++calls;
    printf("%u %u %u %u %u %u %u %d %d %d %d %d\n",
           a bitand b, a bitor b, a xor b, (compl a) bitand 15u,
           c, d, e, both, either, not 0, a not_eq b, calls);
    return 0;
}
