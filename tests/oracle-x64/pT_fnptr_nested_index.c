// covers: C99-6.5.2.1 C99-6.5.2.2 C99-6.5.6 C99-6.5.16
/* The value that selects a pointer to function is itself the result of a call through one with other parameters:
 * in a subscript, in pointer arithmetic, in a compound assignment. The arguments follow the selected pointer. */
#include <stdio.h>
static int medium = 300, large = 70000;
static double part = 0.5;

typedef double (*mix)(double, int, float);
typedef int (*test)(int, double);
typedef void (*narrow)(signed char, unsigned short, _Bool);

static double sum(double a, int b, float c) { return a * 100 + b * 10 + c; }
static double sub(double a, int b, float c) { return a - b - c; }
static int above(int k, double a) { return a > k; }
static void show(signed char a, unsigned short b, _Bool c) { printf("%d %d %d\n", a, b, c); }

struct ops { mix m[3]; test t; narrow n[2]; test u[2]; };
static mix table[3] = {sum, sub, sum};

int main(void) {
    struct ops s = {{sum, sub, sum}, above, {show, show}, {above, above}}, *o = &s;
    mix *p = table, k;
    printf("%g\n", o->m[o->t(1, 3)](1, 2, 3));
    printf("%g\n", table[o->u[1](1, 3)](1, 2, 3));
    printf("%g\n", (*o->m[o->t(1, 3)])(1, 2, 3));
    printf("%g\n", (*(table + o->t(1, 3)))(1, 2, 3));
    printf("%g\n", (*(&table[1] - o->t(1, 3)))(1, 2, 3));
    printf("%g\n", (*(p += o->t(1, 3)))(1, 2, 3));
    printf("%g\n", (k = table[o->t(1, 3)])(1, 2, 3));
    printf("%g\n", (o->t(1, 3) ? table[0] : table[o->t(1, 0)])(1, 2, 3));
    o->n[o->t(1, 3)](medium, large, part);
    o->n[o->u[o->t(1, 3)](1, 0)](medium, large, part);
    printf("%g\n", o->m[o->t(1, 3)](o->m[1](9, 1, 1), o->t(1, 3), o->t(1, 3)));
    return 0;
}
