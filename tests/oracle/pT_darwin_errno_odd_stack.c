/* Regression test: reading plain errno mid-expression inside a function with
 * an odd number of 8-byte locals (f(a, b, errno + g())) must preserve 16-byte
 * stack alignment when calling Darwin libSystem ___error(). */
#include <stdio.h>
#include <errno.h>

static long helper(long x) { return x + 5; }
static long combine(long a, long b, long c) { return a + b + c; }

static long run_odd_locals(void) {
    long a = 10;
    long b = 20;
    long c = 30;
    errno = 0;
    if (rename("/nonexistent_cx_odd_stack_a", "/nonexistent_cx_odd_stack_b") != -1) return -1;
    return combine(a, b, (long)errno + helper(c));
}

int main(void) {
    long r = run_odd_locals();
    int saved = errno;
    printf("ODD_STACK_ERRNO r=%ld e=%d\n", r, saved);
    return (r == 67 && saved == 2) ? 0 : 1;
}
