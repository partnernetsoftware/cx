// covers: C99-6.3.1.1 C99-6.3.1.4
#include <stdio.h>

static void put(volatile _Bool *dst, int take_float, double f, int i) {
    *dst = take_float ? f : i;
}

int main(void) {
    volatile _Bool slot;
    put(&slot, 1, -0x1p-12, 0);
    int a = slot;
    put(&slot, 1, -0.0, 9);
    int b = slot;
    put(&slot, 0, 0.0, -7);
    int c = slot;
    put(&slot, 0, 6.0, 0);
    printf("%d %d %d %d\n", a, b, c, slot);
    return 0;
}
