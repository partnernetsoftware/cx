/* Windows Tape emits freestanding PE without printf. Both Windows backends
 * check the same fixed answers below and report mismatches by exit code. */
#ifndef _WIN32
#include <stdio.h>
#endif

int main(void) {
    int x = 7;
    long r = (long)__builtin_expect_with_probability(x == 7, 1, 0.9);
#ifndef _WIN32
    printf("%ld\n", r);
#endif
    if (r != 1) return 1;
    if (__builtin_expect_with_probability(x != 7, 1, 0.5) != 0) return 2;
    if (__builtin_expect(x++, 0) != 7 || x != 8) return 3;
    if (__builtin_expect_with_probability(__builtin_expect(-x++, 0), 1, 0.25 + 0.25) != -8 || x != 9) return 4;
    if (sizeof(__builtin_expect(x++, 0)) != sizeof(long) || x != 9) return 5;
    return 0;
}
