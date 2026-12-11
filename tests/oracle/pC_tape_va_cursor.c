#include <stdarg.h>
#include <stdio.h>

static double take(va_list args) {
    int a = va_arg(args, int);
    unsigned int b = va_arg(args, unsigned int);
    double c = va_arg(args, double);
    int *p = va_arg(args, int *);
    return a + (int)b + c + *p;
}

static void check(int n, ...) {
    va_list a, b;
    va_start(a, n);
    long prefix = va_arg(a, long);
    va_copy(b, a);
    int first = va_arg(a, int);
    double copied = take(b);
    unsigned int second = va_arg(a, unsigned int);
    double t = va_arg(a, double);
    va_end(b);
    va_end(a);
    printf("%ld %d %u %.2f %.2f\n", prefix, first, second, copied, t);
}

int main(void) {
    int value = 14;
    signed char narrow = -7;
    float half = 0.5f;
    check(1, 12345678900L, narrow, 42u, half, &value);
    return 0;
}
