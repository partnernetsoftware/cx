/* Calls through function pointers of a structure with more arguments than there are registers: odd and even numbers of
 * stack slots, fixed and variadic. */
#include <stdarg.h>
#include <stdio.h>

static long s13(long a0, long a1, long a2, long a3, long a4, long a5, long a6, long a7, long a8, long a9, long a10, long a11, long a12) {
    return a0 + 2 * a1 + 3 * a2 + 4 * a3 + 5 * a4 + 6 * a5 + 7 * a6 + 8 * a7 + 9 * a8 + 10 * a9 + 11 * a10 + 12 * a11 + 13 * a12;
}
static long s20(long a0, long a1, long a2, long a3, long a4, long a5, long a6, long a7, long a8, long a9, long a10, long a11, long a12,
                long a13, long a14, long a15, long a16, long a17, long a18, long a19) {
    return s13(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12) +
           14 * a13 + 15 * a14 + 16 * a15 + 17 * a16 + 18 * a17 + 19 * a18 + 20 * a19;
}
static long sva(int n, ...) {
    va_list ap;
    long s = 0;
    va_start(ap, n);
    for (int i = 0; i < n; i++) s += (i + 1) * va_arg(ap, long);
    va_end(ap);
    return s;
}
struct Box {
    long (*f13)(long, long, long, long, long, long, long, long, long, long, long, long, long);
    long (*f20)(long, long, long, long, long, long, long, long, long, long, long, long, long, long, long, long, long, long, long, long);
    long (*fv)(int, ...);
};

int main(void) {
    struct Box b = {s13, s20, sva};
    printf("%ld\n", b.f13(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13));
    printf("%ld\n", b.f20(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20));
    printf("%ld\n", b.fv(12, 1L, 2L, 3L, 4L, 5L, 6L, 7L, 8L, 9L, 10L, 11L, 12L));
    printf("%ld\n", b.fv(19, 1L, 2L, 3L, 4L, 5L, 6L, 7L, 8L, 9L, 10L, 11L, 12L, 13L, 14L, 15L, 16L, 17L, 18L, 19L));
    return 0;
}
