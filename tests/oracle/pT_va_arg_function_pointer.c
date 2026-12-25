// covers: C99-7.15 C99-6.5.2.2
/* A call of the function pointer that va_arg reads converts its arguments, whatever pointer was used before. */
#include <stdarg.h>
#include <stdio.h>

typedef double (*mix)(double, int, float);
typedef int (*narrow)(signed char, unsigned short, _Bool);
static double sum(double a, int b, float c) { return a * 100 + b * 10 + c; }
static int add(signed char a, unsigned short b, _Bool c) { return a + b + c; }
static int whole(double x) { return (int)x; }
static int (*other)(double) = whole;

static void run(int n, ...) {
    va_list ap;
    va_start(ap, n);
    printf("%d\n", other(n));
    printf("%g\n", va_arg(ap, mix)(other(1), 2.75, 3));
    printf("%d\n", va_arg(ap, narrow)(300, 70000 + other(1), 0.5));
    va_end(ap);
}

int main(void) { run(2, sum, add); return 0; }
