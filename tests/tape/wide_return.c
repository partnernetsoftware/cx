#include <stdio.h>

static long double fraction(void) {
    long double x = 1.5L;
    return x;
}

static long double step(int n) {
    if (!n) return fraction();
    return step(n - 1) + 0.25L;
}

static long double extra(void) {
    return 1.0L + 0x1p-60L;
}

static int seen;

static long double maybe(int n) {
    if (n) return extra();
    seen++;
}

int main(void) {
    long double (*p)(int) = step;
    int sum = 0;
    for (int i = 0; i < 24; i++) sum += (int)(step(i) * 4);
    int nested = (int)(p((int)fraction()) * 4 + step(2) * 4);
    /* C99 6.9.1p12: a caller may discard the result on fallthrough. */
    long double (*indirect)(int) = maybe;
    maybe(0);
    for (int i = 0; i < 16; i++) indirect(0);
    if (seen != 17) return 2;
    int precise = extra() > 1.0L && maybe(1) > 1.0L && indirect(1) > 1.0L;
    printf("%d %d %d\n", sum, nested, precise);
    return sum != 420 || nested != 15 || precise != (sizeof(long double) > 8);
}
