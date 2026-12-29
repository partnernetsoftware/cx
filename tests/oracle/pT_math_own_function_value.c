// covers: C99-7.12
/* The program has a static function of the same name: its address is that function. */
#include <stdio.h>
#include <math.h>
#define tan my_tan
static double tan(double x) { return x + 1; }
#undef tan
static double twice(double (*f)(double), double x) { return f(f(x)); }
int main(void) {
    double (*sin)(double) = my_tan;
    printf("%.12g %.12g %.12g\n", sin(1.0), twice(sin, 1.0), twice(tan, 0.25));
    return 0;
}
