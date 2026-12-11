// covers: C99-6.7.4
#include <stdio.h>

static inline int *state(int delta) {
    static int value = 4;
    value += delta;
    return &value;
}

int main(void) {
    int *first = state(7);
    int a = *first;
    int *second = state(-3);
    printf("%d %d %d %d\n", a, *first, *second, first == second);
    return 0;
}
