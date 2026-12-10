#include <stdio.h>

int main(void) {
    long double one_more = 9007199254740993.0L;
    long double third = 1.0L / 3.0L;
    long double tiny = 1e-4000L;
    long double huge = 1e+4000L;
    double round_trip = (double)(third * 3.0L);
    unsigned long large = 18446744073709551615UL;
    char buf[128];
    int n = snprintf(buf, sizeof buf, "%+.0Lf:%.*Le", one_more, 20, -third);
    printf("%zu %d %s\n", sizeof one_more, n, buf);
    printf("%.21Lf %.2Le %.2Le %.0Lf %.1f %d\n", third, tiny, huge,
           (long double)large, round_trip, one_more > 9007199254740992.0L);
    long double neg_zero = -0.0L;
    long double delta;
    delta = one_more - 9007199254740992.0L;
    printf("%.0Lf %.2Lf %d %.18Lg\n", delta, neg_zero, !neg_zero, third);
    n = snprintf(buf, sizeof buf, "%d%d%d%d%d%d%d%d%d%d%d%d %*.*Lf %hhu %f",
                 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 1, 2, 8, 2, third, 257, round_trip);
    printf("%d [%s]\n", n, buf);
    return 0;
}
