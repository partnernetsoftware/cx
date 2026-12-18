#include <stdio.h>

/* GCC inlining hints are accepted and change nothing observable. */
static __attribute__((always_inline)) inline int add(int a, int b) { return a + b; }
static inline __attribute__((always_inline)) int twice(int a) { return add(a, a); }
static __attribute__((noinline)) int mul(int a, int b) { return a * b; }

int main(void) {
    printf("%d %d %d\n", add(2, 3), twice(4), mul(5, 6));
    return 0;
}
