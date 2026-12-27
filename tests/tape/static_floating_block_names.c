/* The initializer of a static object of floating type sees the names of its block, not those of the file. */
#include <stdio.h>

enum { VAL = 100, K = 7 };
typedef char T;
static int x = 3;
struct S { char c[4]; };
struct R { float f; double d[2]; };

static double file = VAL + 0.25;

static double calls(void) {
    enum { VAL = 9 };
    static double n = VAL;
    n += K;
    return n;
}

int main(void) {
    enum { VAL = 7 };
    static double d = VAL, half = VAL / 2.0, below = -VAL * 0.1;
    static float f = (float)VAL / 3, third = 1.0f / VAL;
    printf("%.0f %.2f %.17g %.9g %.9g\n", d, half, below, (double)f, (double)third);
    {
        typedef double T;
        double x[5];
        struct S { char c[24]; };
        static double size = sizeof(T), array = sizeof x * 1.5, tag = sizeof(struct S) + 0.5;
        printf("%.1f %.1f %.1f\n", size, array, tag);
        enum { VAL = 40, K = VAL + 2 };
        static struct R r = {VAL, {K, .5 * K}};
        static double row[] = {VAL, [2] = K, sizeof(T) > 4 ? VAL : K};
        printf("%.1f %.1f %.1f\n", (double)r.f, r.d[0], r.d[1]);
        printf("%.0f %.0f %.0f %.0f %d\n", row[0], row[1], row[2], row[3], (int)(sizeof x / sizeof *x));
        static double huge = VAL * 1e308 * 10, same = VAL * 0.;
        printf("%d %d\n", huge > 1e308, same == 0);
    }
    static double outer = VAL + K;
    for (int i = 0; i < 2; i++) {
        enum { VAL = 3 };
        static double sum = VAL;
        sum += VAL;
        printf("%.0f ", sum);
    }
    double first = calls(), second = calls();
    printf("%.0f %.0f %.0f %.2f %d\n", outer, first, second, file, x + (int)sizeof(T));
    return 0;
}
