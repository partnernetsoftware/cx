// covers: C99-6.7.3
#include <stdio.h>
typedef const int ReadOnly;
static volatile int published;
static void transfer(volatile int *restrict out, const int *restrict in) {
    *out = *in + 4;
}
int main(void) {
    ReadOnly input = 13;
    const volatile int * const view = &published;
    transfer(&published, &input);
    int before = *view;
    published += 2;
    printf("%d %d\n", before, *view);
    return 0;
}
