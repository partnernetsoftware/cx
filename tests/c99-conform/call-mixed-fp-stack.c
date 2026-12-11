// covers: C99-6.5.2.2
#include <stdio.h>
static double mix(double a, float b, int c, double d, double e, double f,
                  const int *p, double g, double h, float i, double j) {
    return a + 2*b + 3*c + 4*d + 5*e + 6*f + 7*(*p) + 8*g + 9*h + 10*i + 11*j;
}
int main(void) {
    int n = 11;
    printf("%.2f\n", mix(0.5, 1.25f, 3, 2.5, 3.5, 4.5, &n, 5.5, 6.5, 7.25f, 8.5));
    return 0;
}
