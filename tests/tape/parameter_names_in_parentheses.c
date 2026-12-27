/* A name in parentheses that is no type is that of the parameter, in prototypes and in definitions. */
#include <stdio.h>
#include <stdlib.h>

typedef double (*D)(double, double);
double sum(double (x), double (b)) { return x + b; }
static double second(double *a, double b) { return a[1] + b; }
static double id(int x) { return x; }
static double apply(double h(int), double b) { return h(3) + b; }
static double direct(D (d)) { return d(3, 4); }

static double p(double (*f)(double (x), double ((b)))) { return f(3, 4); }
static double q(double (*f)(double (x)[3], double)) { double v[3] = {1, 3, 5}; return f(v, 4); }
static double r(double (*f)(double (x[3]), double)) { double v[3] = {1, 5, 5}; return f(v, 4); }
static double s(double (*f)(double (h)(int), double)) { return f(id, 6); }
static double t(double (*f)(D (d))) { return f(sum); }
static double u(double (*f)(double (intmax_t), double (socklen_t))) { return f(3, 9); }

int main(void) {
    printf("%.0f %.0f %.0f %.0f %.0f %.0f\n", p(sum), q(second), r(second), s(apply), t(direct), u(sum));
    return 0;
}
