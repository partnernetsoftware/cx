// covers: C99-6.3.1.1 6.3.1.8
#include <stdio.h>
int main(void) {
    unsigned short hi = 65535;
    short negative = -9;
    int sum = hi + negative;
    int diff = negative - hi;
    printf("%d %d %d %d\n", sum, diff, negative < hi, ~hi < 0);
    return 0;
}
