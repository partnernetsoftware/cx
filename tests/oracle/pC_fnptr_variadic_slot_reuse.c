/* A local variadic function pointer must not keep the parameter types of the pointer that had its slot before. */
#include <stdarg.h>
#include <stdio.h>

static int ints(int n, ...) {
    va_list ap;
    va_start(ap, n);
    int a = va_arg(ap, int), b = va_arg(ap, int);
    va_end(ap);
    return n * 100 + a * 10 + b;
}
static double doubles(double x, double y, double z, ...) {
    va_list ap;
    va_start(ap, z);
    double w = va_arg(ap, double);
    va_end(ap);
    return x + y * 10 + z * 100 + w * 1000;
}
static double automatic_doubles(void) {
    double (*g)(double, double, double, ...) = doubles;
    return g(1, 2, 3, 4.0);
}
static int automatic_ints(void) {
    int (*g)(int, ...) = ints;
    return g(1, 8, 9);
}
static double static_doubles(void) {
    static double (*g)(double, double, double, ...) = doubles;
    return g(4, 3, 2, 1.0);
}
static int static_ints(void) {
    static int (*g)(int, ...) = ints;
    return g(2, 6, 7);
}
static int blocks(void) {
    int r = 0;
    {
        double (*g)(double, double, double, ...) = doubles;
        r += (int)g(1, 1, 1, 1.0);
    }
    {
        int (*g)(int, ...) = ints;
        r += g(3, 4, 5);
    }
    return r;
}

int main(void) {
    printf("%g\n", automatic_doubles());
    printf("%d\n", automatic_ints());
    printf("%g\n", static_doubles());
    printf("%d\n", static_ints());
    printf("%d\n", blocks());
    return 0;
}
