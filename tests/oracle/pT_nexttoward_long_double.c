/* C99 7.12.11.4: the second argument has type long double, and it may lie between two values of the type of the first. */
#include <math.h>
#include <stdio.h>

#define D(x, y) printf("%a\n", nexttoward(x, y))
#define F(x, y) printf("%a\n", (double)nexttowardf(x, y))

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
    printf("%a %a\n", (nexttoward)(one, (long double)one + 0x1p-60L), (nexttoward)(one, (long double)one - 0x1p-60L));
    printf("%a %a\n", (double)(nexttowardf)(one, (long double)one + 0x1p-60L), (double)(nexttowardf)(one, (long double)one - 0x1p-60L));
    printf("%a %a\n", (nexttoward)(one, 1.0L + 0x1p-60L), (double)(nexttowardf)(one, 1.0L - 0x1p-60L));
    D(1.0, 2.0); D(1.0, 0.0); D(1.0, 1.0); D(0.0, 1.0); D(0.0, -1.0);
    F(1.0f, 2.0); F(1.0f, 0.0); F(1.0f, 1.0); F(0.0f, 1.0); F(0.0f, -1.0);
    printf("%d\n", i);
    return 0;
}
