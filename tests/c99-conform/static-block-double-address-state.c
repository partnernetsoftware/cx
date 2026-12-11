// covers: C99-6.7.8 C99-6.5.16
#include <stdio.h>

static double *update(double delta) {
    static double counter = -0x1.8p+0;
    counter += delta;
    return &counter;
}

int main(void) {
    double *one = update(0.5);
    int before = (int)(*one * 4.0);
    double *two = update(-0.25);
    printf("%d %d %d\n", before, (int)(*one * 4.0), one == two);
    return 0;
}
