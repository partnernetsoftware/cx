/* A by-value record parameter has the alignment of its type. */
#include <stdarg.h>
#include <stdio.h>

typedef struct { __attribute__((aligned(16))) int a; char b; } Wide;
typedef struct { __attribute__((aligned(16))) int a; int b[5]; } Half;
typedef struct { char tag; Wide in; } Holder;
typedef struct { int a, b, c; } Plain;

static int off(const void *p, int n) { return (int)((unsigned long long)p & (unsigned)(n - 1)); }

static int one(Wide v) { return off(&v, 16) * 1000 + v.a + v.b; }
static int two(char c, Half v, int k) { return off(&v, 16) * 1000 + c + v.a + v.b[4] + k; }
static int many(int k, Plain p, Wide v, Half h, Wide w, Plain q) {
    return off(&v, 16) * 1000 + off(&h, 16) * 1000 + off(&w, 16) * 1000 + k + p.c + v.a * 2 + h.b[0] * 3 + w.b * 4 + q.a * 5;
}
static int nested(int k, Holder h) { return off(&h.in, 16) * 1000 + h.tag + h.in.a + k; }
static int stacked(int a, int b, int c, int d, int e, int f, int g, Wide v) {
    int n[a];
    n[0] = 5;
    return off(&v, 16) * 1000 + a + b + c + d + e + f + g + v.a + n[0];
}
static int variadic(Wide v, ...) {
    va_list ap;
    va_start(ap, v);
    int x = va_arg(ap, int);
    double y = va_arg(ap, double);
    va_end(ap);
    return off(&v, 16) * 1000 + v.a + x * 10 + (int)y;
}
static int deep(int n, Wide v) {
    v.a += n;
    return n ? off(&v, 16) * 1000 + deep(n - 1, v) : v.a;
}
static Wide change(Wide v) { v.a += off(&v, 16) + 1; return v; }

int main(void) {
    Wide v = {4, 5}, w = {7, 8};
    Half h = {3, {1, 2, 3, 4, 5}};
    Plain p = {1, 2, 3};
    Holder o = {6, {9, 1}};
    int (*fp)(char, Half, int) = two;
    printf("%d %d %d\n", one(v), two(1, h, 2), fp(1, h, 3));
    { char pad[3] = {1, 2, 3}; printf("%d %d\n", one(w) + pad[1], many(1, p, v, h, w, p)); }
    printf("%d %d %d\n", nested(2, o), stacked(1, 2, 3, 4, 5, 6, 7, v), variadic(w, 3, 2.5));
    printf("%d %d %d\n", deep(5, v), change(v).a, v.a);
    return 0;
}
