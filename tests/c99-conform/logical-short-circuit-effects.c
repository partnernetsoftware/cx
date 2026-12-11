// covers: C99-6.5.15
#include <stdio.h>
static int trace;
static int step(int digit, int value) {
    trace = trace * 10 + digit;
    return value;
}
int main(void) {
    int a = step(1, 0) && step(2, 3);
    int b = step(3, 8) || step(4, 0);
    int c = step(5, -1) && step(6, 7);
    int d = step(7, 0) || step(8, 0);
    int e = (a || c) ? step(9, 17) : step(2, 21);
    printf("%d %d %d %d %d %d; %d\n", a, b, c, d, e, trace, 3 ^ 6);
    return 0;
}
