/* A function that may call itself gives that call only the live part of its frame, so the parts of its frame change
 * places.  The arguments of a variadic call must stay together with the word in front of them that says who the caller
 * is.  Each function below has another number of live slots at the call of itself (LOCALS, DEPTH) and other variadic calls. */
#ifdef __linux__
#include <dlfcn.h> /* a program that loads libraries has functions that others call */
void *volatile found;
void look(void) { found = dlsym(0, "none"); }
#endif
#include <stdarg.h>
#include <stdio.h>

static long long total(int n, ...) {
    va_list ap;
    long long s = n;
    va_start(ap, n);
    while (n-- > 0) s = s * 10 + va_arg(ap, int);
    va_end(ap);
    return s;
}
static long long mixed(const char *f, ...) {
    va_list ap;
    long long s = 1;
    va_start(ap, f);
    for (; *f; f++) s = s * 7 + (*f == 'd' ? (long long)(va_arg(ap, double) * 4) : *f == 'l' ? va_arg(ap, long long) : va_arg(ap, int));
    va_end(ap);
    return s;
}
/* leaves other values where the next frames will be */
static long long same(long long v) {
    volatile long long old[60];
    for (int i = 0; i < 60; i++) old[i] = 8 * i + 1;
    return v + (old[7] != 57);
}

#define LOCALS0
#define SUM0 0
#define LOCALS1 long long a = n + 1;
#define SUM1 a * 2
#define LOCALS2 LOCALS1 long long b = n + 2;
#define SUM2 (SUM1 + b * 3)
#define LOCALS3 LOCALS2 long long c = n + 3;
#define SUM3 (SUM2 + c * 4)
#define LOCALS4 LOCALS3 long long d = n + 4;
#define SUM4 (SUM3 + d * 5)
#define DEPTH0(call) call
#define DEPTH1(call) same(n + 1) + (call)
#define DEPTH2(call) same(n + 2) + (same(n + 1) + (call))
#define CALL1 total(1, n + 1)
#define CALL2 mixed("i", n)
#define CALL3 total(2, n, n + 1)
#define CALL4 mixed("dil", n * 0.25, n, 7LL)
#define FUNCTION(L, D, C)                                                \
    static long long f##L##D##C(int n) {                                      \
        if (same(n) <= 0) return 1;                                      \
        long long t = CALL##C;                                                \
        LOCALS##L                                                        \
        long long r = DEPTH##D(f##L##D##C(n - 1));                            \
        t += CALL##C;                                                    \
        t += total(7, n, n, n, n, n, n, n);                              \
        return (r * 3 + t + SUM##L) % 100003;                            \
    }
#define CALLS(X, L, D) X(L, D, 1) X(L, D, 2) X(L, D, 3) X(L, D, 4)
#define DEPTHS(X, L) CALLS(X, L, 0) CALLS(X, L, 1) CALLS(X, L, 2)
#define ALL(X) DEPTHS(X, 0) DEPTHS(X, 1) DEPTHS(X, 2) DEPTHS(X, 3) DEPTHS(X, 4)
ALL(FUNCTION)

/* the same with a row of arguments that does not fit in registers */
#define LONG1 total(5, n, 1, 2, 3, 4)
#define LONG2 total(6, n, 1, 2, 3, 4, 5)
#define LONG3 total(7, n, 1, 2, 3, 4, 5, 6)
#define LONG4 total(8, n, 1, 2, 3, 4, 5, 6, 7)
#define WIDE(L, D, C)                                                                   \
    static long long g##L##D##C(int n, long long p, long long q, long long o) {                              \
        if (same(n) <= 0) return p + q * 2 + o * 3;                                      \
        LOCALS##L                                                                       \
        long long r = g##L##D##C(n - 1, p + n, q + 2, o + 3);                                 \
        r += DEPTH##D(LONG##C);                                                         \
        return (r * 3 + p + q + o + SUM##L) % 100003;                                    \
    }
ALL(WIDE)

/* one variadic function calls itself through another, by a pointer */
static long long walk(int n, ...);
static long long visit(int n, long long seed) {
    long long (*p)(int, ...) = walk;
    long long v = n <= 0 ? seed : p(n - 1, seed + n, n * 0.5) + total(3, n, 1, 2);
    return (v + mixed("ld", seed, 0.25)) % 100003;
}
static long long walk(int n, ...) {
    va_list ap;
    va_start(ap, n);
    long long seed = va_arg(ap, long long);
    double half = va_arg(ap, double);
    va_end(ap);
    return visit(n, seed) + (long long)(half * 2);
}

#define PRINT(L, D, C) printf(#L #D #C " %lld\n", f##L##D##C(4));
#define PRINT_WIDE(L, D, C) printf(#L #D #C " %lld\n", g##L##D##C(4, 1, 2, 3));
int main(void) {
    ALL(PRINT)
    ALL(PRINT_WIDE)
    printf("%lld\n", walk(6, 3LL, 1.5));
    return 0;
}
