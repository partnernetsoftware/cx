// covers: C11-6.5.1.1
/* _Generic tells pointers to function apart by the result and the parameters. Other operands than a name are in
 * tests/oracle-arm64/pT_generic_function_expression.c. */
#include <stdio.h>

typedef int (*one)(int);
typedef int (*real)(double);
typedef double (*mix)(double, int, float);
typedef double (*mix_float)(double, int, double);
typedef double (*two)(double, int);
typedef int (*narrow)(signed char, unsigned short);
typedef int (*other)(unsigned char, unsigned short);
typedef void (*none)(void);
typedef int (*list)(int, ...);

static int f_one(int a) { return a; }
static int f_real(double a) { return (int)a; }
static double f_mix(double a, int b, float c) { return a * 100 + b * 10 + c; }
static double f_two(double a, int b) { return a + b; }
static int f_narrow(signed char a, unsigned short b) { return a + b; }
static void f_none(void) { }
static int f_list(int n, ...) { return n; }

#define KIND(e) _Generic(e, mix_float: 1, two: 2, mix: 3, real: 4, list: 5, one: 6, other: 7, narrow: 8, none: 9, default: 0)

int main(void) {
    one single = f_one;
    none quiet = f_none;
    printf("%d %d %d %d\n", KIND(f_one), KIND(f_real), KIND(f_mix), KIND(f_two));
    printf("%d %d %d\n", KIND(f_narrow), KIND(f_none), KIND(f_list));
    printf("%d %d\n", KIND(single), KIND(quiet));
    printf("%d %d\n", _Generic(f_mix, double (*)(double, int): 1, double (*)(double, int, float): 2, default: 3),
           _Generic(single, int (*)(double): 1, int (*)(int): 2, default: 3));
    printf("%g\n", _Generic(f_mix, mix: f_mix, default: f_two)(1, 2, 3));
    return 0;
}
