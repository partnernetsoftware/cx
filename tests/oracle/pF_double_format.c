#include <stdio.h>
int main(void) {
    char b[128];
    double x = 1.234567895;
    double neg = -12.345;
    double z = -0.0;
    fprintf(stderr, "|%+010.2f|% .3E|%#.4g|%g|%.0e|%g|\n", neg, 1e-9, 12.5, z, 9.5, 999999.5);
    printf("|%f|%.2f|%7.2f|%7.4f|%8.2f|%.8f|%-6.2f|%3.0f|%.1f|%.4g|\n", x, 0.005, neg, x, 1e15, x, neg, 2.5, 3.75, 1e-9);
    int n = snprintf(b, sizeof b, "|%#.*g|%*.*f|%g|%G|%g|\n", 4, 0.000099995, -8, 2, z, 0.0/0.0, 1.0/0.0, -1.0/0.0);
    printf("%d:%s", n, b);
    n = snprintf(b, 5, "%.8f", x);
    printf("%d:%s\n", n, b);
    printf("%d\n", snprintf(0, 0, "%.8f", x));
    return 0;
}
