/* Records given to a variadic function through a pointer, and records with a long double.  Prints one line for each call. */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

typedef struct { unsigned char m4[7]; int m5; } T0;
struct L { long double a; };
struct M { int i; long double a; };
struct __attribute__((packed)) K { char c; double d; };

static long after(const char *f, ...) {
    va_list v;
    va_start(v, f);
    T0 t = va_arg(v, T0);
    long h = t.m5 * 1000L + va_arg(v, int);
    va_end(v);
    return h;
}

static void wide(int n, ...) {
    va_list v;
    va_start(v, n);
    struct L b = va_arg(v, struct L);
    int i = va_arg(v, int);
    struct M m = va_arg(v, struct M);
    double d = va_arg(v, double);
    va_end(v);
    printf("wide %g %d %d %g %g\n", (double)b.a, i, m.i, (double)m.a, d);
}

static void packed(int n, ...) {
    va_list v;
    va_start(v, n);
    struct K b = va_arg(v, struct K);
    int i = va_arg(v, int);
    va_end(v);
    printf("packed %d %g %d\n", b.c, b.d, i);
}

int main(void) {
    T0 t;
    struct L l;
    struct M m;
    struct K k = {3, 9.5};
    memset(&t, 0, sizeof t);
    t.m5 = 7;
    l.a = 9.5L;
    m.i = 4;
    m.a = -2.25L;
    printf("after %ld\n", after("Ai", t, 5));
    wide(1, l, 5, m, 0.5);
    packed(1, k, 5);
    long (*volatile pa)(const char *, ...) = after;
    void (*volatile pw)(int, ...) = wide, (*volatile pp)(int, ...) = packed;
    printf("after %ld\n", pa("Ai", t, 6));
    pw(1, l, 6, m, 1.5);
    pp(1, k, 6);
    return 0;
}
