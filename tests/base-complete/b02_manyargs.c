#include <stdio.h>
#include <stdarg.h>
static long sum8(long a, long b, long c, long d, long e, long f, long g, long h) {
    return a + b*2 + c*3 + d*4 + e*5 + f*6 + g*7 + h*8;
}
static long vsum(int n, ...) {
    va_list ap;
    va_start(ap, n);
    long s = 0;
    for (int i = 0; i < n; i++) s += va_arg(ap, long);
    va_end(ap);
    return s;
}
int main(void) {
    long s1 = sum8(1, 2, 3, 4, 5, 6, 7, 8);
    long s2 = vsum(6, 10L, 20L, 30L, 40L, 50L, 60L);
    printf("%ld %ld\n", s1, s2);
    return (s1 == 204 && s2 == 210) ? 0 : 1;
}
