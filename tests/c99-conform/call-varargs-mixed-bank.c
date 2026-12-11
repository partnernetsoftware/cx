// covers: C99-6.5.2.2 7.15
#include <stdarg.h>
#include <stdio.h>

static void inspect(int groups, ...) {
    va_list args;
    va_start(args, groups);
    int sum = 0;
    double weighted = 0.0;
    for (int i = 0; i < groups; ++i) {
        int n = va_arg(args, int);
        double d = va_arg(args, double);
        sum += (i + 1) * n;
        weighted += (i + 1) * d;
    }
    va_end(args);
    printf("%d %.2f\n", sum, weighted);
}

int main(void) {
    inspect(9, (signed char)-3, 0.5f, (short)5, 0.75, 7, -1.25, 9, 1.5,
            11, 2.0, 13, -2.5, 15, 3.0, 17, 3.75, 19, -4.25);
    return 0;
}
