// covers: C99-7.15 C99-6.5.2.2
#include <stdarg.h>
#include <stdio.h>

struct record { int a; long b; };
static struct record source = {11, 19};
static int marker = 73;

static long consume(va_list ap) {
    int a = va_arg(ap, int);
    long b = va_arg(ap, long);
    double c = va_arg(ap, double);
    int *p = va_arg(ap, int *);
    struct record r = va_arg(ap, struct record);
    long q = va_arg(ap, long);
    long s = va_arg(ap, long);
    long t = va_arg(ap, long);
    long u = va_arg(ap, long);
    return a + b + (long)(2.0 * c) + *p + r.a + r.b + q + s + t + u;
}

static long forward(va_list ap) {
    va_list nested;
    va_copy(nested, ap);
    long result = consume(nested);
    va_end(nested);
    return result;
}

static void split(int named, ...) {
    va_list ap, first, second;
    va_start(ap, named);
    int prefix = va_arg(ap, int);
    va_copy(first, ap);
    va_copy(second, first);
    source.a = 97;
    long a = forward(first);
    long b = consume(second);
    long c = consume(ap);
    va_end(second);
    va_end(first);
    va_end(ap);
    printf("%d %ld %ld %ld %d\n", prefix, a, b, c, source.a);
}

int main(void) {
    signed char prefix = -9;
    float fraction = 2.5f;
    split(1, prefix, -3, 70L, fraction, &marker, source, 13L, 17L, 23L, 29L);
    return 0;
}
