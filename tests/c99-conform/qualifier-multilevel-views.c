// covers: C99-6.7.3 C99-6.5.16
#include <stdio.h>
int main(void) {
    int a = 7, b = 19;
    int *p = &a;
    int **owner = &p;
    int *const *read_slot = owner;
    const volatile int *view = *read_slot;
    int first = *view;
    *owner = &b;
    view = *read_slot;
    **owner += 4;
    printf("%d %d %d\n", first, *view, *read_slot == &b);
    return 0;
}
