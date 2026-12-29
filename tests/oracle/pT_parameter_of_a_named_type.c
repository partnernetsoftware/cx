// covers: C99-6.7.5.3
/* The headers declare these names: each parameter in question is a pointer to a function. */
#include <stdint.h>
#include <stdio.h>

typedef short T;
static double id(intptr_t x) { return x; }
static double low(uint8_t x) { return x; }
static double half(T x) { return x / 2.0; }
static double size(size_t x) { return x + 1; }
static double a(double (*g)(intptr_t), double b) { return (g == id ? g(3) : 0) + b; }
static double b(double (*g)(uint8_t), double b) { return (g == low ? g(3) : 0) + b; }
static double c(double (*g)(T), double b) { return (g == half ? g(3) : 0) + b; }
static double d(double (*g)(size_t), double b) { return (g == size ? g(3) : 0) + b; }

static double w(double (*f)(double (intptr_t), double)) { return f(id, 4); }
static double x(double (*f)(double (uint8_t), double)) { return f(low, 4); }
static double y(double (*f)(double (T), double)) { return f(half, 4); }
static double z(double (*f)(double (size_t), double)) { return f(size, 4); }

int main(void) {
    printf("%.1f %.1f %.1f %.1f\n", w(a), x(b), y(c), z(d));
    return 0;
}
