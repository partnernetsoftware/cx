#include <stdarg.h>
#include <stdio.h>
struct S { int a; };
struct Pair { double d; int i; };
struct Large { long long x[3]; };
static int read_values(int n, ...) {
    va_list ap;
    va_start(ap, n);
    struct S s = va_arg(ap, struct S);
    struct Pair pair = va_arg(ap, struct Pair);
    struct Large big = va_arg(ap, struct Large);
    int last = va_arg(ap, int);
    va_end(ap);
    s.a++;
    return n + s.a + (int)pair.d + pair.i + (int)big.x[2] + last;
}
int main(void) {
    int (*p)(int, ...) = read_values;
    struct S s = {1};
    struct Pair pair = {3.5, 4};
    struct Large big = {{6, 7, 8}};
    int r = p(1, s, pair, big, 24);
    printf("%d %d\n", r, s.a);
    return 0;
}
