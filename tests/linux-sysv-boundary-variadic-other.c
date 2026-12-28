/* The other file of tests/linux-sysv-boundary-variadic.c and of tests/linux-sysv-boundary-record.c.  It declares two
 * variadic functions of the first without '...': programs do that, and the call then goes through the ordinary entry
 * of the function.  k_rec is variadic here and declared without '...' in the second. */
#include <stdarg.h>
#include <stdlib.h>
struct Pair { long a, b; };
int k_cmp(const void *, const void *);
int k_sum(int, int);
static int (*const table[1])(int, int) = {k_sum};

int other_sort(void) {
    int x[5] = {3, 1, 5, 2, 4}, r = 0;
    qsort(x, 5, sizeof *x, k_cmp);
    for (int i = 0; i < 5; i++) r = r * 10 + x[i];
    return r;
}

int other_calls(void) {
    int (*p)(int, int) = k_sum;
    return k_sum(3, 4) * 10000 + p(5, 6) * 100 + table[0](7, 8);
}

long k_rec(int n, ...) {
    va_list ap;
    va_start(ap, n);
    struct Pair r = va_arg(ap, struct Pair);
    va_end(ap);
    return n * 100 + r.a * 10 + r.b;
}
