#include <math.h>
#include <stdio.h>

static void show(double x) {
    printf("%.14e %.14e\n", sin(x), cos(x));
}

int main(void) {
    printf("%.14e %.14e\n", sin(2), cos(2));
    show(-0.0);
    show(0.12);
    show(-1.5707963267948966);
    show(3.1415926535897931);
    show(4.8);
    show(-6.3);
    show(1e-300);
    show(1e20);
    show(-1e100);
    show(1.7976931348623157e308);
    return 0;
}
