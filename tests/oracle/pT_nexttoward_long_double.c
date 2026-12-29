/* C99 7.12.11.4: the second argument has type long double, and it may lie between two values of the type of the first. */
#include <math.h>
#include <stdio.h>
#include <string.h>

/* The bits: %a may write one value in several ways. */
static unsigned long long bits(double d) { unsigned long long u; memcpy(&u, &d, 8); return u; }

#define D(x, y) printf("%016llx\n", bits(nexttoward(x, y)))
#define F(x, y) printf("%016llx\n", bits(nexttowardf(x, y)))

int main(void) {
    volatile double one = 1.0;
    int i = 0;
    long double list[2] = {2.0L, 0.0L};
    D(1.0, (long double)one + 0x1p-60L); D(1.0, (long double)one - 0x1p-60L); D(-1.0, -(long double)one - 0x1p-60L);
    D(1.0, 1.0L); D(0.0, 1.0L); D(0.0, -1.0L); D(-0.0, 0.0L); D(0.0, -0.0L);
    D(0x1p-1074, 0.0L); D(-0x1p-1074, 0.0L); D(0x1.fffffffffffffp1023, HUGE_VAL); D(1.0 / 0.0, 0.0L);
    F(1.0f, 1.0L + 0x1p-40L); F(1.0f, 1.0L - 0x1p-40L); F(-1.0f, -1.0L - 0x1p-40L);
    F(0.0f, 1.0L); F(-0.0f, 0.0L); F(0x1p-149f, 0.0L); F(0x1.fffffep127f, HUGE_VAL); F(1.0f, 1.0L);
    printf("%d %d\n", nexttoward(0.0 / 0.0, 1.0L) != 0.0, nexttowardf(1.0f, 0.0 / 0.0) != 0.0f);
    D(1.0, list[i++]);
    D(1.0, nexttoward(1.0, 2.0L));
    printf("%016llx %016llx\n", bits((nexttoward)(one, (long double)one + 0x1p-60L)), bits((nexttoward)(one, (long double)one - 0x1p-60L)));
    printf("%016llx %016llx\n", bits((nexttowardf)(one, (long double)one + 0x1p-60L)), bits((nexttowardf)(one, (long double)one - 0x1p-60L)));
    printf("%016llx %016llx\n", bits((nexttoward)(one, 1.0L + 0x1p-60L)), bits((nexttowardf)(one, 1.0L - 0x1p-60L)));
    D(1.0, 2.0); D(1.0, 0.0); D(1.0, 1.0); D(0.0, 1.0); D(0.0, -1.0);
    F(1.0f, 2.0); F(1.0f, 0.0); F(1.0f, 1.0); F(0.0f, 1.0); F(0.0f, -1.0);
    printf("%d\n", i);
    return 0;
}
