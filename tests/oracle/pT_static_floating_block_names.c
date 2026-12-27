// covers: C99-6.2.1
/* The initializer of a static object of floating type sees the names of its block, not those of the file. */
#include <stdio.h>

enum { VAL = 100, K = 7 };
typedef char T;
static int x = 3;
static double file = VAL + 0.25;

static double calls(void) {
    enum { VAL = 9 };
    static double n = VAL;
    n += K;
    return n;
}

int main(void) {
    enum { VAL = 7 };
    static double d = VAL, half = VAL / 2.0, below = -VAL * 0.5;
    printf("%.0f %.2f %.2f\n", d, half, below);
    {
        enum { VAL = 40, K = VAL + 2 };
        static double row[3] = {VAL, K, VAL / 16.0};
        static float f = K;
        printf("%.0f %.0f %.1f %.0f\n", row[0], row[1], row[2], (double)f);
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
