/* Regression test (X152): ternary with 64-bit zero arm and comparison else-arm used directly as condition. */
#include <stdio.h>

static int check_if(int c, long long z, int i) {
    if (c ? z : (i < 3)) return 1;
    return 0;
}

static int check_while(int c, long long z, int i) {
    int n = 0;
    while (c ? z : (i < 3)) { n++; if (n > 2) break; i = 5; }
    return n;
}

static int check_nested(int c, long long z, int i) {
    return (c ? z : (i == 5)) ? 10 : 20;
}

int main(void) {
    int r1 = check_if(1, 0LL, 5);
    int r2 = check_if(1, 0LL, 1);
    int r3 = check_if(0, 0LL, 1);
    int r4 = check_if(0, 0LL, 5);
    int r5 = check_if(1, 7LL, 5);
    int w1 = check_while(1, 0LL, 5);
    int w2 = check_while(0, 0LL, 1);
    int n1 = check_nested(1, 0LL, 5);
    int n2 = check_nested(0, 0LL, 5);
    printf("%d %d %d %d %d %d %d %d %d\n", r1, r2, r3, r4, r5, w1, w2, n1, n2);
    return 0;
}
