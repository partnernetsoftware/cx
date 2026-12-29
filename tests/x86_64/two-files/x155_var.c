/* With macro.c, in both orders: a macro of another file does not name a variable of this one. */
#include <stdio.h>
int macro_value(void);
static int N = 98;
int K = 97;
int main(void) {
    int *p = &N;
    printf("%d %d %d\n", N, K, macro_value());
    *p = 50;
    K += 3;
    printf("%d %d %d\n", N, *p, K);
    return 0;
}
