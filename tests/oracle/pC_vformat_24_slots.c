/* vsnprintf and vfprintf read every variadic argument a caller passed, also past the sixteenth. */
#include <stdarg.h>
#include <stdio.h>

static int text(char *b, size_t n, const char *f, ...) {
    va_list ap;
    va_start(ap, f);
    int r = vsnprintf(b, n, f, ap);
    va_end(ap);
    return r;
}
static int line(const char *f, ...) {
    va_list ap;
    va_start(ap, f);
    int r = vfprintf(stdout, f, ap);
    va_end(ap);
    return r;
}
static int rest(const char *f, ...) {
    va_list ap;
    va_start(ap, f);
    int first = va_arg(ap, int);
    double second = va_arg(ap, double);
    int r = vfprintf(stdout, f, ap);
    va_end(ap);
    return r * 1000 + first + (int)second;
}

int main(void) {
    char b[256];
    int n = text(b, sizeof b, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d", 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
    printf("%d %s\n", n, b);
    n = text(b, sizeof b, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d", 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17);
    printf("%d %s\n", n, b);
    n = text(b, sizeof b, "%d %.1f %s %c %d %.1f %s %c %d %.1f %s %c %d %.1f %s %c %d %.1f %s %c %lld", 1, 1.5, "a", 'b', 2, 2.5,
             "c", 'd', 3, 3.5, "e", 'f', 4, 4.5, "g", 'h', 5, 5.5, "i", 'j', 123456789012LL);
    printf("%d %s\n", n, b);
    n = line("%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n", 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14,
             15, 16, 17, 18, 19, 20, 21, 22, 23);
    printf("%d\n", n);
    n = rest("%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n", 100, 20.0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
             16, 17, 18, 19);
    printf("%d\n", n);
    return 0;
}
