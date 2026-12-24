/* The 32-bit x86 calling conventions have no meaning on a 64-bit target: GCC ignores them everywhere. */
#include <stdio.h>

void __attribute__((stdcall)) f(void);
int __attribute__((__stdcall__)) add(int a, int b);
__attribute__((cdecl)) static double scale(double x, float y, int z);
static long long __attribute__((fastcall, noinline)) many(long long a, long long b, long long c, long long d, long long e, long long g, long long h);
extern int late(int x) __attribute__((__cdecl__));

typedef int (__attribute__((stdcall)) *binary)(int, int);
typedef int __attribute__((fastcall)) unary(int);
struct ops { binary b; int (__attribute__((cdecl)) *u)(int); };
struct pair { int a; double b; };

static int n;
void __attribute__((stdcall)) f(void) { n++; }
int __attribute__((__stdcall__)) add(int a, int b) { return a * 10 + b; }
static double scale(double x, float y, int z) { return x * y + z; }
static long long __attribute__((fastcall, noinline)) many(long long a, long long b, long long c, long long d, long long e, long long g, long long h) {
    return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * g + 7 * h;
}
int late(int x) { return x - 1; }
static struct pair __attribute__((stdcall)) both(struct pair p) { p.a++; p.b *= 2; return p; }

static int call(int (__attribute__((stdcall)) *cb)(int, int), int v) { return cb(v, v + 1); }

int main(void) {
    f();
    f();
    struct ops o = {add, late};
    unary *u = late;
    int (__attribute__((stdcall)) *local)(int, int) = add;
    struct pair p = both((struct pair){4, 1.5});
    printf("%d %d %.2f\n", n, add(4, 2), scale(1.5, 2.0f, 3));
    printf("%lld\n", many(1, 2, 3, 4, 5, 6, 7));
    printf("%d %d %d %d %d\n", o.b(1, 2), o.u(5), u(9), local(7, 8), call(add, 3));
    printf("%d %.1f\n", p.a, p.b);
    return 0;
}
