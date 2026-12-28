#include <stdio.h>

static int f(a) int a; { return a; }
static int flag(x) _Bool x; { return x; }
static int pair();
static int early(void) { return pair(4, 2.5f); }
static int pair(a, b) int a; double b; { return a + (int)(b * 2); }
static int pair(int, double);
static int inc(int x) { return x + 1; }
static int apply(a, p, n, h, bias)
    int h(int);
    int bias, *p, a[], n;
{ return h(a[n]) + *p * 10 + bias; }
static int narrow(int, double, int);
static int narrow(c, x, s)
    short s;
    register float x;
    unsigned char c;
{ return c + (int)(x * 4) + s + (int)sizeof x; }

int main(void) {
    int a[2] = {3, 7};
    int (*fp)(int, double) = pair;
    printf("%d %d %d %d %d %d %d\n", flag((_Bool)256), f(17), early(), pair(2, 3.5), fp(1, 4.5),
           apply(a, &a[0], 1, inc, 5), narrow(250, 1.75, -9));
    return 0;
}
