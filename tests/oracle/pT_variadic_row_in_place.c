/* A variadic call whose argument row is where its arguments were evaluated. A function with one named parameter stores the
 * second argument, which came in a register, into that row; nothing else of the caller may be there. */
#include <stdarg.h>
#include <stdio.h>
struct S16 { long a, b; };
struct S24 { long a, b, c; };
struct F4 { float a, b, c, d; };
static long one(int n, ...) {
    va_list ap;
    long r;
    va_start(ap, n);
    r = va_arg(ap, int);
    if (n == 16) { struct S16 s = va_arg(ap, struct S16); r = r * 10 + s.a * 100 + s.b; }
    if (n == 24) { struct S24 s = va_arg(ap, struct S24); r = r * 10 + s.a * 100 + s.b * 1000 + s.c; }
    if (n == 4) { struct F4 s = va_arg(ap, struct F4); r = r * 10 + (long)(s.a * 100 + s.b * 1000 + s.c + s.d * 7); }
    r = r * 3 + va_arg(ap, int);
    va_end(ap);
    return r;
}
static long first(int n, ...) {
    va_list ap;
    va_start(ap, n);
    struct S16 s = va_arg(ap, struct S16);
    long r = s.a * 100 + s.b;
    r = r * 3 + va_arg(ap, int);
    r = r * 3 + va_arg(ap, int);
    va_end(ap);
    return r;
}
int main(void) {
    struct S16 s = {5, 6};
    struct S24 t = {7, 8, 9};
    struct F4 f = {1, 2, 3, 4};
    printf("%ld %ld %ld %ld\n", one(16, 1, s, 2), one(24, 1, t, 2), one(4, 1, f, 2), first(16, s, 1, 2));
    printf("%ld\n", 1000 + one(16, (int)one(24, 3, t, 4) % 100, s, (int)first(16, s, 3, 4)) + one(1, 2, 3));
    printf("%ld %ld %ld\n", s.b, t.c, (long)f.d);
    return 0;
}
