// covers: C99-6.7.5.3
/* The type in an attribute of the first declarator does not become the type of the second one. */
#include <stdio.h>
static double half(double a, float b) { return a / 2 + b; }
typedef double (*half_ptr)(double, float);
typedef int (*two_ptr)(int, int);
half_ptr first __attribute__((aligned(sizeof(two_ptr)))), second = half;
int main(void) {
    printf("%g %d\n", second(3, 1), first == 0);
    return 0;
}
