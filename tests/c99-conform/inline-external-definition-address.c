// covers: C99-6.7.4
#include <stdio.h>

inline int scale_bias(int x) { return x * 3 - 2; }
extern int scale_bias(int x);
static int (*const published)(int) = &scale_bias;

int main(void) {
    printf("%d %d %d\n", scale_bias(7), published(-3), published == &scale_bias);
    return 0;
}
