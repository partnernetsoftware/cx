// covers: C99-6.7.2.2 C99-6.3.1.1
#include <limits.h>
#include <stdio.h>

enum Edge { FLOOR = INT_MIN, DEBT = -1, CEILING = INT_MAX };
static long widen(enum Edge n) { return (long)n; }

int main(void) {
    enum Edge e = FLOOR;
    long low = widen(e);
    long sum = widen(CEILING) + low;
    printf("%ld %ld %d %d\n", low, sum, e < DEBT, widen(DEBT) == -1L);
    return 0;
}
