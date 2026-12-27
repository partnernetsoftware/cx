/* A name after typeof of a function, without a star, declares a function: at file scope, in a block, as a parameter
 * and in a typedef. The operand is a name, a pointer after a star, or either in parentheses. */
#include <stdarg.h>
#include <stdio.h>
static int medium = 300, large = 70000;
static double part = 0.5;

struct pair { double a, b; };
static int two(int a, int b) { return a * 10 + b; }
static double half(double a, float b) { return a / 2 + b; }
static int bits(signed char a, unsigned short b, _Bool c) { return a * 100 + b * 10 + c; }
static double first(struct pair p, int n) { return p.a * n + p.b; }
static int count(int n, ...) {
    va_list ap;
    double s = 0;
    va_start(ap, n);
    while (n--) s = s * 10 + va_arg(ap, double);
    va_end(ap);
    return (int)s;
}
struct ops { int n; double (*h)(double, float); int (*row[2])(signed char, unsigned short, _Bool); };
static struct ops g = {1, half, {bits, bits}};
static double (*ptr)(double, float) = half;

__typeof__(two) later;
extern __typeof__(half) later_half;
static __typeof__(two) hidden;
static __typeof__((bits)) later_bits;
static __typeof__(first) later_first;
static __typeof__(count) later_count;
static __typeof__(*ptr) from_ptr;
static __typeof__(*g.h) from_member;
static __typeof__(**g.row) from_row;
static __typeof__(**&half) from_stars;
typedef __typeof__(half) half_fn;
typedef __typeof__(*ptr) star_fn;
static half_fn from_type;
static star_fn from_star_type;

static double block(void) {
    __typeof__(half) only;
    return only(9, 1) + (*only)(11, 1);
}
static double call(__typeof__(half) f, half_fn g, star_fn *h) { return f(3, 1) + g(5, 1) * 10 + h(7, 1) * 100; }

int main(void) {
    printf("%d %d %d\n", (int)sizeof(__typeof__(two)), (int)sizeof(__typeof__(*ptr) *), (int)sizeof(__typeof__(ptr)));
    printf("%g\n", block());
    printf("%d %g %d\n", later(3, 4), later_half(3, 1), hidden(5, 6));
    printf("%d %g %d\n", later_bits(medium, large, part), later_first((struct pair){1, 2}, 3), later_count(2, 1.5f, 2.5));
    printf("%g %g %d %g\n", from_ptr(3, 1), from_member(3, 1), from_row(medium, large, part), from_stars(3, 1));
    printf("%g %g\n", from_type(3, 1), from_star_type(3, 1));
    {
        __typeof__(two) later;
        extern __typeof__(half) later_half;
        half_fn *p = half;
        star_fn *q = later_half;
        double (*z)(double, float) = later_half;
        printf("%d %g\n", later(5, 6), later_half(5, 1));
        printf("%d %g\n", (*later)(7, 8), (*later_half)(7, 1));
        printf("%g %g %g\n", p(7, 1), (*q)(7, 1), z(7, 1));
    }
    printf("%g\n", call(half, later_half, from_ptr));
    return 0;
}

int later(int a, int b) { return two(b, a); }
double later_half(double a, float b) { return half(a, b) + 1; }
static int hidden(int a, int b) { return a - b; }
static int later_bits(signed char a, unsigned short b, _Bool c) { return a + b + c; }
static double later_first(struct pair p, int n) { return p.a - p.b * n; }
static int later_count(int n, ...) {
    va_list ap;
    double s = 0;
    va_start(ap, n);
    while (n--) s = s * 2 + va_arg(ap, double);
    va_end(ap);
    return (int)(s * 10);
}
static double from_ptr(double a, float b) { return a * 3 - b; }
static double from_member(double a, float b) { return a * 4 - b; }
static int from_row(signed char a, unsigned short b, _Bool c) { return a - b - c; }
static double from_stars(double a, float b) { return a * 5 - b; }
static double from_type(double a, float b) { return a * 6 - b; }
static double from_star_type(double a, float b) { return a * 7 - b; }
double only(double a, float b) { return a * 2 - b; }
