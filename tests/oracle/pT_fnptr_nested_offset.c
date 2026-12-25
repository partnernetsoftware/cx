// covers: C99-6.5.2.2 C99-6.5.6
/* As pT_fnptr_nested_index.c, with the pointer to function selected by pointer arithmetic. */
#include <stdio.h>

typedef double (*mix)(double, int, float);
typedef int (*test)(int, double);

static double sum(double a, int b, float c) { return a * 100 + b * 10 + c; }
static double sub(double a, int b, float c) { return a - b - c; }
static int above(int k, double a) { return a > k; }

struct ops { test t; };
static mix table[3] = {sum, sub, sum};

int main(void) {
    struct ops s = {above}, *o = &s;
    mix *p = table;
    printf("%g\n", (*(table + o->t(1, 3)))(1, 2, 3));
    printf("%g\n", (*(&table[1] - o->t(1, 3)))(1, 2, 3));
    printf("%g\n", (*(p += o->t(1, 3)))(1, 2, 3));
    return 0;
}
