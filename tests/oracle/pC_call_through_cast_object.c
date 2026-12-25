// covers: C99-6.3.2.3 C99-6.5.2.2
/* A call through a dereferenced cast of an object to a pointer to function. The object has another function pointer type, and
 * each call converts it back to the type of the function. */
#include <stdio.h>

typedef void (*Any)(void);
struct holder { Any p; Any t[2]; };
struct point { int x; };

static int next(int a) { return a + 1; }
static short less(short a) { return a - 1; }
static unsigned char byte(int a) { return a; }
static unsigned below(unsigned a) { return a - 1; }
static long long wide(long long a) { return a - (1LL << 40); }
static double half(int a) { return a / 2.0; }
static float twice(float a) { return a * 2; }
static int mixed(float a, double b) { return a * b; }
static void bump(int *p) { ++*p; }
static int field(struct point *p, char *s) { return p->x + s[0]; }
static int apply(int (*f)(int), int n) { return f(n); }
static int first(const char *s, ...) { return s[0]; }
static int eight(int a, int b, int c, int d, int e, int f, int g, int h)
{
    return a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7 + h * 8;
}
static Any get(int i) { return i ? (Any)next : 0; }

int main(void)
{
    Any q = (Any)next, *z = &q;
    struct holder h = {(Any)next, {(Any)next, (Any)next}}, *r = &h;
    printf("%d %d %d %d\n", (*(int (*)(int))q)(5), (*(int (*)())q)(6), (**(int (*)(int))q)(7), (*(int (*)(int))*z)(8));
    printf("%d %d %d\n", (*(int (*)(int))h.p)(1), (*(int (*)(int))r->t[1])(2), (**(int (*)(int))r->p)(3));
    printf("%d %d\n", (*(int (*)(int))get(1))(4), (*(int (*)(int))q)((*(int (*)(int))z[0])(1)));
    unsigned long long number = (unsigned long long)next;
    printf("%d %d\n", (*(int (*)(int))number)(1), (*(int (*)(int))(number + 0))(2));
    q = (Any)less;
    printf("%d\n", (*(short (*)(short))q)(-5));
    q = (Any)byte;
    printf("%d\n", (*(unsigned char (*)(int))q)(-5));
    q = (Any)below;
    printf("%u\n", (*(unsigned (*)(unsigned))q)(0));
    q = (Any)wide;
    printf("%lld %lld\n", (*(long long (*)(long long))q)(1), (**(long long (*)(long long))q)(1) >> 3);
    q = (Any)half;
    printf("%g\n", (*(double (*)(int))q)(3) * 2);
    q = (Any)twice;
    printf("%g\n", (*(float (*)(float))q)(1.25f) + 1);
    q = (Any)mixed;
    printf("%d\n", (*(int (*)(float, double))q)(2.5f, 4));
    int n = 0;
    q = (Any)bump;
    (*(void (*)(int *))q)(&n);
    (**(void (*)(int *))q)(&n);
    printf("%d\n", n);
    struct point p = {4};
    q = (Any)field;
    printf("%d\n", (*(int (*)(struct point *, char *))q)(&p, "A"));
    q = (Any)apply;
    printf("%d\n", (*(int (*)(int (*)(int), int))q)(next, 4));
    q = (Any)first;
    printf("%d\n", (*(int (*)(const char *, ...))q)("A", 1, 2.0));
    q = (Any)eight;
    printf("%d\n", (*(int (*)(int, int, int, int, int, int, int, int))q)(1, 2, 3, 4, 5, 6, 7, 8));
    return 0;
}
