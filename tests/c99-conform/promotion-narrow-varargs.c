// covers: C99-6.3.1.1 C99-6.5.2.2
#include <stdarg.h>
#include <stdio.h>
static int sum(int first, ...) {
    va_list ap;
    va_start(ap, first);
    int a = va_arg(ap, int);
    int b = va_arg(ap, int);
    int c = va_arg(ap, int);
    int d = va_arg(ap, int);
    va_end(ap);
    return first + a + b + c + d;
}
int main(void) {
    signed char a = -101;
    unsigned char b = 229;
    short c = -30101;
    unsigned short d = 60003;
    printf("%d %d %d %d; %d\n", a, b, c, d, sum(7, a, b, c, d));
    return 0;
}
