// covers: C99-6.5.2.2
/* The caller owns the place of a record result: sizes, calls in arguments, recursion, pointers to function in every kind
 * of object, results that are not used, and a result that overlaps its destination. */
#include <stdio.h>
#include <stdlib.h>
#define KIND(name, elem, n) \
    typedef struct { elem v[n]; } name; \
    static name make_##name(int s) { name r; for (int i = 0; i < n; i++) r.v[i] = (elem)(s + i); return r; } \
    static unsigned long long sum_##name(name r) { unsigned long long t = 0; for (int i = 0; i < n; i++) t = t * 3 + (unsigned long long)r.v[i]; return t; } \
    static name next_##name(name r, int by) { for (int i = 0; i < n; i++) r.v[i] += (elem)by; return r; } \
    static name deep_##name(int k) { if (k <= 0) return make_##name(1); return next_##name(deep_##name(k - 1), (int)deep_##name(k - 2).v[0] % 5); } \
    static void run_##name(void) { \
        name (*p)(int) = make_##name; name a = make_##name(4), b; \
        make_##name(9); p(9); \
        b = p(5); \
        printf(#name " %llu %llu %llu", sum_##name(a), sum_##name(b), sum_##name(p(6))); \
        a = next_##name(a, 2); a = a; b = a = next_##name(next_##name(a, 1), (int)make_##name(3).v[n - 1]); \
        printf(" %llu %llu %llu\n", sum_##name(b), sum_##name(deep_##name(5)), \
            sum_##name(make_##name(1)) + sum_##name(make_##name(2)) * 2 + sum_##name(make_##name(3)) * 3 + sum_##name(make_##name(4)) * 4 \
            + sum_##name(p(5)) * 5 + sum_##name(p(6)) * 6 + sum_##name(p(7)) * 7 + sum_##name(p(8)) * 8 + sum_##name(p(9)) * 9 + sum_##name(p(10))); \
    }
KIND(C1, char, 1) KIND(C3, char, 3) KIND(S2, short, 2) KIND(I3, int, 3) KIND(L1, long, 1) KIND(L2, long, 2) KIND(L3, long, 3)
KIND(D2, double, 2) KIND(F3, float, 3) KIND(L128, long, 128) KIND(L129, long, 129) KIND(L300, long, 300)

typedef L3 (*Maker)(int);
typedef L3 (*Makers[3])(int);
struct table { int n; Maker one; Maker list[2]; };
static L3 twice(int s) { L3 r = make_L3(2 * s); r.v[0] += make_L3(s).v[2]; return r; }
static Maker pick(int i) { return i ? twice : make_L3; }
static unsigned long long through(Makers m, Maker one, int i) {
    (*m[i])(1); m[i](2); (**m)(3); one(4);
    return sum_L3((*m[i])(5)) + sum_L3(m[i](6)) * 2 + sum_L3((*one)(7));
}
static Maker file_scope[2] = {make_L3, twice};
static unsigned long long pointers(int i) {
    struct table t = {1, twice, {make_L3, twice}}, *p = &t;
    static Maker kept = twice;
    Makers m; m[0] = make_L3; m[1] = twice; m[2] = make_L3;
    p->one(1); t.list[i](1); (*p->list[i])(1); file_scope[i](1); pick(i)(1); kept(1); (i ? twice : make_L3)(1); (kept = twice)(1);
    return sum_L3(p->one(1)) + sum_L3(t.list[i](2)) * 2 + sum_L3((*p->list[i])(3)) * 3 + sum_L3(file_scope[i](4)) * 4
        + sum_L3(pick(i)(5)) * 5 + sum_L3(kept(6)) * 6 + (unsigned long long)pick(1)(7).v[1] + through(m, pick(0), i);
}
static int order(const void *a, const void *b) { return (int)(twice(*(const int *)a).v[1] - twice(*(const int *)b).v[1]); }
static L3 leaves(int k) { for (int i = 0; ; i++) { L3 r = make_L3(i); if (r.v[2] > k) return i & 1 ? r : twice(i); } }

int main(void) {
    run_C1(); run_C3(); run_S2(); run_I3(); run_L1(); run_L2(); run_L3(); run_D2(); run_F3(); run_L128(); run_L129(); run_L300();
    printf("%llu %llu\n", pointers(0), pointers(1));
    int v[6] = {5, 2, 9, 1, 7, 3};
    qsort(v, 6, sizeof *v, order);
    for (int i = 0; i < 6; i++) printf("%d ", v[i]);
    printf("%llu %llu\n", sum_L3(leaves(7)), sum_L3(leaves(8)));
    return 0;
}
