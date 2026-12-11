// covers: C99-6.7.3
/* Positive C99-6.7.3 type qualifiers oracle test:
 * Verifies const reads, reassigning pointer-to-const (const int *cp = &a; cp = &b;),
 * writing through const-pointer-to-mutable (int *const mp = &m; *mp = 9;),
 * and volatile reads/writes.
 */
#include <stdio.h>

static const int g_c = 17;

int main(void) {
    const int a = 10;
    const int b = 20;
    const int *cp = &a;
    int sum = *cp;
    cp = &b;
    sum += *cp;

    int m = 5;
    int *const mp = &m;
    *mp = 9;
    sum += m + g_c;

    volatile int v = 3;
    v = v + 4;
    printf("%d %d %d\n", sum, m, v);
    return 0;
}
