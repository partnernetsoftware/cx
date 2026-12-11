#include <stdio.h>
typedef struct { long a; long b; long c; } Triple;
int main(void) {
    Triple x;
    x.a = 111; x.b = 222; x.c = 333;
    Triple y;
    y.a = 0; y.b = 0; y.c = 0;
    y = x;
    printf("%ld %ld %ld\n", y.a, y.b, y.c);
    return 0;
}
