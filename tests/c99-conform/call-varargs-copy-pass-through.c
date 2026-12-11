// covers: C99-7.15 C99-6.5.2.2
#include <stdarg.h>
#include <stdio.h>

static int load_pair(va_list ap) {
    int x = va_arg(ap, int);
    double y = va_arg(ap, double);
    return 10 * x + (int)(y * 2.0);
}

static int check(int tag, ...) {
    va_list ap, copy;
    va_start(ap, tag);
    va_copy(copy, ap);
    int a = load_pair(copy);
    va_end(copy);
    int b = load_pair(ap);
    va_end(ap);
    return a + 100 * b + tag;
}

int main(void) {
    signed char small = -3;
    float fraction = 2.5f;
    printf("%d\n", check(1, small, fraction));
    return 0;
}
