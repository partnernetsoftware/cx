// covers: C99-6.5.16 6.5.2.2
#include <stdio.h>

union Payload { int values[3]; double unused; };
static union Payload make(int base) {
    union Payload value = {{base, base + 3, base + 7}};
    return value;
}

int main(void) {
    union Payload a, b, c;
    c = (a = b = make(10));
    b.values[0] = 29;
    printf("%d %d %d %d\n", a.values[0], b.values[0], c.values[1], c.values[2]);
    return 0;
}
