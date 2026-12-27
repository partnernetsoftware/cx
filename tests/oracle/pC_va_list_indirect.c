// covers: C99-7.15
#include <stdarg.h>
#include <stdio.h>

static int next(va_list *p) { return va_arg(*p, int); }
static long mixed(va_list *p) {
    int *value = va_arg(*p, int *);
    int first = next(p);
    double fraction = va_arg(*p, double);
    long wide = va_arg(*p, long);
    return first + (long)(fraction * 4) + wide + *value;
}

static void walk(int count, ...) {
    va_list ap, copy;
    va_start(ap, count);
    va_copy(copy, ap);
    long total = mixed(&ap);
    int *marker = va_arg(copy, int *);
    int prefix = next(&copy);
    for (int i = 0; i < count; i++) total += (i + 1) * next(&ap);
    int last = va_arg(ap, int);
    va_end(copy);
    va_end(ap);
    printf("%ld %d %d %d\n", total, prefix, last, *marker);
}

int main(void) {
    int marker = 19;
    walk(8, &marker, -11, 2.25, 5000000000L, 1, -2, 3, -4, 5, -6, 7, -8, 73);
    walk(0, &marker, 21, -0.5, -88L, -91);
    return 0;
}
