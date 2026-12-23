/* A record result lives until the full expression ends, whatever is called before that: other arguments, subscripts,
 * operands, variadic callees that read it late, and calls of the same function for records past 1024 bytes. */
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

typedef struct { long long m[5]; } Five;
typedef struct { int m[300]; } Large;
typedef struct { char c; } Byte;
typedef struct { double x; float y; } Real;
typedef struct { int a, b; } Pair;
typedef struct { Five five; Pair pair; } Nested;

static Five five(int q) { Five r; for (int i = 0; i < 5; i++) r.m[i] = q + i; return r; }
static Large large(int q) { Large r; for (int i = 0; i < 300; i++) r.m[i] = q + i; return r; }
static Byte byte(int q) { Byte r = {(char)q}; return r; }
static Real real(int q) { Real r = {q + 0.5, q + 0.25f}; return r; }
static Pair pair(int a, int b) { Pair r = {a, b}; return r; }
static Nested nested(int q) { Nested r; r.five = five(q); r.pair = pair(q, q + 1); return r; }

/* V, after N rounds of calls that return every kind of record */
static int after(int v, int n) {
    for (int i = 0; i < n; i++) {
        Five f = five(i); Large l = large(i); Byte b = byte(i); Real r = real(i); Nested k = nested(i);
        v += (int)f.m[0] + l.m[0] + b.c + (int)r.x + k.pair.a - 5 * i;
    }
    return v;
}
static long long three(Five a, Large b, Five c) { return a.m[0] * 1000000 + b.m[299] * 1000 + c.m[4]; }
static long long two(Large a, Large b) { return a.m[0] * 10000LL + b.m[1]; }
static long long mixed(Byte a, Real b, Pair c, Nested d, Five e, Large f, int g) {
    return a.c + (long long)(b.x * 10) + c.a * 100 + c.b * 1000 + d.five.m[1] * 10000 + d.pair.b * 100000 + e.m[2] * 10000000 + f.m[3] * 100000000LL + g;
}
static long long late(int n, ...) {
    va_list ap;
    long long r = 0;
    va_start(ap, n);
    for (int i = 0; i < n; i++) {
        after(1, 9);
        Five f = va_arg(ap, Five);
        after(1, 9);
        Large l = va_arg(ap, Large);
        r = r * 100 + f.m[1] + l.m[2];
    }
    va_end(ap);
    return r;
}
static long long late_small(int n, ...) {
    va_list ap;
    long long r = 0;
    va_start(ap, n);
    while (n--) {
        after(1, 9);
        Five f = va_arg(ap, Five);
        r = r * 100 + f.m[1];
    }
    va_end(ap);
    return r;
}
static Five same(Five a) { return a; }
static Large same_large(Large a) { return a; }
static Five pick(Five a, Five b, int first) { return first ? a : b; }
static Five deep(int n) { if (!n) return five(7); Five r = pick(deep(n - 1), five(n), n & 1); r.m[0] += n; return r; }
static Large deep_large(int n) { if (!n) return large(3); if (n & 1) return deep_large(n - 1); Large r = deep_large(n - 1); r.m[0] += n; return r; }
static int compare(const void *a, const void *b) { return after(*(const int *)a, 3) - after(*(const int *)b, 3); }
struct Calls { Five (*five)(int); Large (*large)(int); long long (*two)(Large, Large); };

#define SHOW(...) printf("%lld\n", (long long)(__VA_ARGS__));
int main(void) {
    struct Calls calls = {five, large, two}, *p = &calls;
    int yes = after(1, 1);
    SHOW(three(five(1), large(2), five(after(3, 9))))
    SHOW(two(large(1), large(2)))
    SHOW(two(same_large(large(1)), same_large(large(2))))
    SHOW(mixed(byte(1), real(2), pair(3, 4), nested(5), five(7), large(8), after(9, 9)))
    SHOW(late_small(3, five(1), five(after(2, 9)), five(3)))
    SHOW(late(1, five(1), large(2)))
    SHOW(calls.two(calls.large(1), p->large(after(2, 9))))
    SHOW((*p->two)((*calls.large)(4), large(5)))
    SHOW(five(29).m[after(2, 9)] * 100 + after(25, 9))
    SHOW(*(five(29).m + after(3, 9)))
    SHOW(nested(4).five.m[after(1, 9)] + nested(5).pair.b)
    SHOW((yes ? five(10) : five(20)).m[after(1, 9)])
    SHOW(pick(yes ? five(1) : five(2), !yes ? five(3) : five(4), after(0, 9)).m[0])
    SHOW((after(1, 9), five(6)).m[0] + after(1, 9))
    SHOW(deep(9).m[0] + deep_large(8).m[0])
    SHOW(five(1).m[0] + five(2).m[0] * five(3).m[0] - five(4).m[0] / five(2).m[0] + (five(1).m[0] < five(after(2, 9)).m[0]))
    Five a[3], x;
    a[after(1, 9)] = five(40); SHOW(a[1].m[3])
    x = a[0] = five(70); SHOW(x.m[1] + a[0].m[2])
    Five list[3] = {five(1), five(after(2, 9)), same(five(3))}; SHOW(list[0].m[0] * 100 + list[1].m[0] * 10 + list[2].m[0])
    Nested whole = {five(after(8, 9)), pair(after(1, 9), after(2, 9))}; SHOW(whole.five.m[0] * 100 + whole.pair.a * 10 + whole.pair.b)
    int v[9] = {5, 1, 9, 2, 8, 3, 7, 4, 6};
    qsort(v, 9, sizeof *v, compare);
    for (int i = 0; i < 9; i++) printf("%d", v[i]);
    puts("");
    int turns = 0;
    while (two(large(turns), large(after(turns, 1))) < 30000) turns++;
    SHOW(turns)
    for (turns = 0; three(five(turns), large(-299), five(after(turns, 9))) < 5000000; turns++) ;
    SHOW(turns)
    SHOW((int)sizeof(five(after(1, 1))) + (int)sizeof(large(1).m))
    return 0;
}
