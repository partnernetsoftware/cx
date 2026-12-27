/* The value of a file-scope pointer has the declared type also as an operand of ?:. */
#include <stdio.h>

struct pair { int p, q; };
static float reals[3] = {1, 2, 3};
static struct pair pairs[2] = {{7, 8}, {9, 10}};
static int ints[3] = {4, 5, 6};
static float *real;
static struct pair *pair;
static int *whole, **deep;

int main(void) {
    int yes = ints[0] == 4;
    int *p = ints;
    float *f = reals;
    struct pair *r = pairs;
    real = reals; pair = pairs; whole = ints; deep = &whole;
    printf("%g", *((yes ? real : 0) + 1)); printf(" %g", (yes ? real : f)[2]); printf(" %g\n", (!yes ? f : real)[1]);
    printf("%d %d\n", (yes ? pair : r)[1].q, ((yes ? pair : 0) + 1)->p);
    printf("%d %d %d\n", (yes ? whole : 0)[2], *(*(yes ? deep : 0) + 1), (yes ? deep : &p)[0][2]);
    return 0;
}
