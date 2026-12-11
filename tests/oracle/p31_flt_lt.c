#include <stdio.h>
int main(void) {
    double a = 1.0;
    double b = 2.0;
    printf("%d %d\n", a < b ? 1 : 0, b < a ? 1 : 0);
    return 0;
}
