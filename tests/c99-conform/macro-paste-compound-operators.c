// covers: C99-6.10.3
#include <stdio.h>

#define JOIN(a,b) a ## b
#define APPLY(x,a,b,y) ((x) JOIN(a,b) (y))

int main(void) {
    unsigned int value = 3u;
    unsigned int a = APPLY(value, <<, =, 4);
    unsigned int b = APPLY(value, ^, =, 5u);
    int c = value JOIN(>, =) 50u;
    printf("%u %u %d %u\n", a, b, c, value);
    return 0;
}
