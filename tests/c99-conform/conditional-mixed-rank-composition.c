// covers: C99-6.3.1.8 C99-6.5.15
#include <stdio.h>

static int eval(int choose) {
    long s = -7L;
    unsigned int u = 2U;
    unsigned long wide = 3UL;
    return ((choose ? s : u) < 0) * 4 + ((choose ? s : wide) > wide) * 2 +
           ((choose ? (choose ? s : u) : 1.5) == -7.0);
}

int main(void) {
    printf("%d %d\n", eval(0), eval(1));
    return 0;
}
