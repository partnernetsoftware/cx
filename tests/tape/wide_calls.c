#include <stdio.h>
#include <string.h>

static long double seed = 0x1.0000000000000002p0L;

static long double add(long double x, int n, long double y) {
    x = x + y;
    return x + n;
}

static long double descend(int n, long double x) {
    if (!n) return x;
    return descend(n - 1, x + 0.125L) - 0.0625L;
}

/* Compare all x87 value bits, not the six bytes of padding. */
static void show(long double value) {
    unsigned char b[10];
    memcpy(b, &value, 10);
    for (int i = 9; i >= 0; i--) printf("%02x", (unsigned)b[i]);
    puts("");
}

int main(void) {
    {
        long double x = 5, y = x--;
        if (y != 5 || x != 4) return 1;
        show(y);
    }
    show(descend(7, seed));
    show(add(add(seed, 0, 0.25L), 0, add(0.125, 0, 0.25L)));
    long double x = seed;
    for (int i = 0; i < 12; i++) x = add(x, 0, 0.03125L);
    show(x);
    long double (*combine)(long double, int, long double) = add;
    show(combine(seed, 0, 0.125L));
    show(seed);
    const char *fmt = "%*.5Lf %d %s %La\n";
    printf(fmt, 12, x, 73, "tail", seed);
    return 0;
}
