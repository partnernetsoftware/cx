#include <stdio.h>

/* The value of an assignment is the value its object has afterwards, in the type of the object: for every spelling of
 * the object, with a constant and a variable on the right, as an integer, in a condition, in arithmetic, as an
 * argument and assigned on. */

typedef long long I64;
static I64 id(I64 v) { return v; }

#define VALUES(TYPE, OBJECT, OP, RIGHT) do { \
    I64 wide = (OBJECT OP RIGHT); \
    int truth = (OBJECT OP RIGHT) ? 1 : 0; \
    I64 more = (OBJECT OP RIGHT) + 1; \
    I64 passed = id(OBJECT OP RIGHT); \
    TYPE other; \
    I64 chained = other = OBJECT OP RIGHT; \
    double real = (OBJECT OP RIGHT); \
    printf(" %lld/%d/%lld/%lld/%lld/%g/%lld", wide, truth, more, passed, chained, real, (I64)OBJECT); \
} while (0)

#define TYPE_CASES(NAME, TYPE, CONSTANT) \
    struct NAME##_s { char pad; TYPE m; }; \
    static TYPE NAME##_global; \
    static void NAME##_param(TYPE p, I64 v) { \
        printf("\n  param"); VALUES(TYPE, p, =, v); VALUES(TYPE, *(&p), =, v); VALUES(TYPE, *(&p), =, CONSTANT); \
    } \
    static void NAME##_pointer(TYPE *p, struct NAME##_s *s, I64 v) { \
        printf("\n  pointer"); VALUES(TYPE, *p, =, v); VALUES(TYPE, p[1], =, v); VALUES(TYPE, *(p + 1), =, CONSTANT); \
        VALUES(TYPE, s->m, =, v); VALUES(TYPE, *(&s->m), =, v); \
    } \
    static void NAME(I64 v) { \
        TYPE x = 0, a[2] = {0, 0}; \
        static TYPE kept; \
        struct NAME##_s s = {0, 0}; \
        printf(#TYPE " %lld", v); \
        VALUES(TYPE, x, =, v); VALUES(TYPE, x, =, CONSTANT); VALUES(TYPE, *(&x), =, v); VALUES(TYPE, *(&x), =, CONSTANT); \
        printf("\n  objects"); VALUES(TYPE, a[1], =, v); VALUES(TYPE, s.m, =, v); VALUES(TYPE, *(&s.m), =, v); VALUES(TYPE, kept, =, v); \
        VALUES(TYPE, NAME##_global, =, v); VALUES(TYPE, *(&NAME##_global), =, v); \
        NAME##_param(0, v); \
        NAME##_pointer(a, &s, v); \
        x = 1; \
        printf("\n  compound %lld", (I64)(x += v)); \
        printf(" %lld", (I64)(*(&x) += v)); \
        printf(" %lld", (I64)(x ^= v)); \
        printf(" %lld", (I64)(*(&x) |= v)); \
        x = (TYPE)-1; \
        printf(" %lld", (I64)++x); \
        printf(" %lld", (I64)--*(&x)); \
        printf(" %lld", (I64)(*(&x))--); \
        printf(" %lld\n", (I64)x); \
    }

TYPE_CASES(as_uchar, unsigned char, 511)
TYPE_CASES(as_schar, signed char, 200)
TYPE_CASES(as_short, short, 70000)
TYPE_CASES(as_ushort, unsigned short, 65536)
TYPE_CASES(as_int, int, 8589934597LL)
TYPE_CASES(as_unsigned, unsigned, 8589934591LL)
TYPE_CASES(as_wide, I64, 8589934591LL)

static void other_types(I64 v) {
    _Bool b;
    float f, g[2];
    double d = f = 0.1, e = *(&f) = 0.3, h = g[1] = 16777217.0;
    int i = b = v, j = *(&b) = v, k = f = 2.75, whole;
    double back = whole = 2.75, deref = *(&whole) = -2.75;
    printf("other %d %d %d %.17g %.17g %.17g %g %g\n", i, j, k, d, e, h, back, deref);
}

int main(void) {
    static const I64 values[] = {256, 511, -129, 40000, 4294967296LL, 4294967295LL};
    for (int i = 0; i < 6; i++) {
        as_uchar(values[i]);
        as_schar(values[i]);
        as_short(values[i]);
        as_ushort(values[i]);
        as_int(values[i]);
        as_unsigned(values[i]);
        as_wide(values[i]);
        other_types(values[i]);
    }
    return 0;
}
