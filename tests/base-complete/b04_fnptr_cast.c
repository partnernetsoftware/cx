#include <stdio.h>
static long add3(long a, long b, long c) { return a + b + c; }
static long mul2(long a, long b) { return a * b; }
int main(void) {
    void *p1 = (void *)add3;
    void *p2 = (void *)mul2;
    long (*f1)(long, long, long) = (long (*)(long, long, long))p1;
    long (*f2)(long, long) = (long (*)(long, long))p2;
    long r = f1(3, 4, 5) + f2(6, 7);
    printf("%ld\n", r);
    return r == 54 ? 0 : 1;
}
