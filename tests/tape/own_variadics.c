/* A program that calls its own variadic functions where the platform may call them too: win/arm64 always, osx/arm64 when the
 * program imports a function of libSystem.  Built with --via-tape and run by tools/check-darwin-run.cx. */
#ifdef __APPLE__
#pragma cx import "libSystem" fcntl
int fcntl(int, int, ...);
#endif
#include <stdarg.h>
#include <stdio.h>

struct small { char tag[7]; int v; };
struct big { long a, b, c; };
struct pair { double x, y; };

static long ints(const char *f, ...) {
    va_list ap;
    va_start(ap, f);
    long h = 0;
    for (; *f; f++) h = h * 10 + (*f == 'l' ? va_arg(ap, long) : va_arg(ap, int));
    va_end(ap);
    return h;
}
static double doubles(int n, int skip, ...) {
    va_list ap;
    va_start(ap, skip);
    double s = 0;
    while (skip-- > 0) (void)va_arg(ap, int);
    while (n-- > 0) s = s * 10 + va_arg(ap, double);
    va_end(ap);
    return s;
}
static long records(int n, ...) {
    va_list ap, again;
    va_start(ap, n);
    va_copy(again, ap);
    struct small s = va_arg(ap, struct small);
    struct big b = va_arg(ap, struct big);
    struct pair p = va_arg(ap, struct pair);
    int last = va_arg(ap, int);
    va_end(ap);
    struct small t = va_arg(again, struct small);
    va_end(again);
    return (((s.v * 10L + b.a) * 10 + b.c) * 10 + (long)(p.x + p.y)) * 100 + last * 10 + (t.v == s.v && t.tag[6] == 'g' && n == 4);
}
static long nested(int n, ...) {
    va_list ap;
    va_start(ap, n);
    long r = ints("iii", va_arg(ap, int), 5, 2);
    r = r * 10 + va_arg(ap, int);
    va_end(ap);
    return r;
}

int main(void) {
    struct small s = {{'a', 'b', 'c', 'd', 'e', 'f', 'g'}, 7};
    struct big b = {5, 0, 2};
    struct pair p = {1.5, 2.5};
    long (*volatile q)(const char *, ...) = ints;
    int ok = 1;
#ifdef __APPLE__
    ok = fcntl(1, 1) >= 0;
#endif
    printf("%d %ld %ld %ld\n", ok, ints("ii", 7, 5), ints("iliiliiiii", 1, 2L, 3, 4, 5L, 6, 7, 8, 9, 1), q("il", 4, 2L));
    printf("%.2f %.2f %.2f\n", doubles(1, 0, 9.5), doubles(3, 1, 7, 1.0, 2.5, 3.25), doubles(9, 0, 1., 2., 3., 4., 5., 6., 7., 8., 9.));
    printf("%ld %ld\n", records(4, s, b, p, 6), nested(2, 7, 9));
    return 0;
}
