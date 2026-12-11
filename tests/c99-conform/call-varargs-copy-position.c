// covers: C99-7.15
#include <stdarg.h>
#include <stdio.h>

static void inspect(int count, ...) {
    va_list original, copied;
    va_start(original, count);
    int first = va_arg(original, int);
    va_copy(copied, original);
    unsigned long a = va_arg(original, unsigned long);
    unsigned long b = va_arg(copied, unsigned long);
    int c = va_arg(copied, int);
    int d = va_arg(original, int);
    va_end(copied);
    va_end(original);
    printf("%d %lu %lu %d %d\n", first, a, b, c, d);
}

int main(void) {
    inspect(3, -7, 123456789UL, 31);
    return 0;
}
