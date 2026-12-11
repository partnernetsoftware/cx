// covers: C99-6.5.15 C99-6.3.1.1
#include <stdio.h>

static int check(int choose, signed char a, unsigned short b) {
    return (choose ? a : b) * 2 - 11;
}

int main(void) {
    signed char a = -13;
    unsigned short b = 40000;
    printf("%d %d %zu\n", check(1, a, b), check(0, a, b), sizeof(1 ? a : b));
    return 0;
}
