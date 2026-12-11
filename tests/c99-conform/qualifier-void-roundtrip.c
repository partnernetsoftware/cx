// covers: C99-6.7.3 C99-6.5.16
#include <stdio.h>
static const volatile void *erase(const volatile int *p) { return p; }
int main(void) {
    volatile int value = 5;
    volatile int *p = &value;
    volatile void *opaque = p;
    volatile int *back = opaque;
    const volatile int *read = erase(back);
    *back = 13;
    printf("%d %d %d\n", *read, p == back, read == &value);
    return 0;
}
