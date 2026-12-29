/* As tests/oracle/pT_static_floating_block_names.c, for long double. */
#include <stdio.h>

enum { VAL = 100 };
struct R { float f; long double l[2]; };
struct S { char c[4]; };

int main(void) {
    enum { VAL = 7 };
    double x[5];
    static long double l = VAL / 3.0L, minus = -(long double)VAL / 10, size = sizeof x * 1.5L;
    static struct R r = {VAL, {VAL, .1L * VAL}};
    struct S { char c[24]; };
    static long double tag = sizeof(struct S) + 0.5L;
    printf("%.17Lg %.17Lg %.1Lf %.1f %.1Lf %.17Lg\n", l, minus, size, (double)r.f, r.l[0], r.l[1]);
    printf("%d %d %d\n", l == 7 / 3.0L, minus == -7.0L / 10, r.l[1] == .1L * 7);
    printf("%.1Lf\n", tag);
    return l == 7 / 3.0L ? 0 : 1;
}
