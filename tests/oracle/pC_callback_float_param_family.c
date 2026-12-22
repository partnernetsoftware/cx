/* A floating argument reaches a function called through a pointer, whatever the kind of the parameter beside
 * it: every kind before and after a float, a double and an int, called directly, through a static and a local
 * pointer, a typedef, a member and a callback.  On win/x86_64 a float that followed a record, a union, or a
 * pointer to one, or a function pointer, arrived as 0. */
#include <stdio.h>

enum E { E0, E2 = 7 };
struct S3 { char c[3]; };
struct S4 { int a; };
struct F8 { float a, b; };
struct S28 { long long a; char b[20]; };
union U { int a; long long b; };
typedef struct { int a; } Rec;
typedef union { int a; long long b; } Uni;
typedef int (*Fn)(int);
typedef int Int;
typedef unsigned long long Ull;

static struct S3 s3 = {{1, 2, 3}};
static struct S4 s4 = {4};
static struct F8 f8 = {0.5f, 1.5f};
static struct S28 s28 = {28, "x"};
static union U u = {4};
static Rec rec = {6};
static Uni uni = {9};
static int fn(int a) { return a + 1; }
static float gf = 2.5f;
static double gd = 3.5;
static int gi = -6;
static signed char gc = -3;
static unsigned short gs = 65535;
static unsigned gu = 4294967295u;
static long long gl = 8589934592LL;
static unsigned long long gull = 18446744073709551615ULL;
static _Bool gb = 1;

static int bad, rows;

static void check(const char *what, const char *how, double got, double want) {
    rows++;
    if (got != want) { bad++; printf("%s %s got %g want %g\n", what, how, got, want); }
}

/* R NAME(PARAMS) computes EXPR; called with ARGS it gives WANT directly and through every kind of pointer */
#define CASE(R, NAME, PARAMS, ARGS, EXPR, WANT) \
    static R NAME(PARAMS) { return (R)(EXPR); } \
    static R (*NAME##_p)(PARAMS) = NAME; \
    typedef R (*NAME##_t)(PARAMS); \
    static struct { int z; R (*m)(PARAMS); } NAME##_s = {1, NAME}; \
    static R NAME##_cb(R (*h)(PARAMS)) { return h(ARGS); } \
    static void NAME##_run(void) { \
        NAME##_t t = NAME; \
        R (*l)(PARAMS) = NAME; \
        check(#NAME, "direct", (double)NAME(ARGS), WANT); \
        check(#NAME, "static pointer", (double)NAME##_p(ARGS), WANT); \
        check(#NAME, "local pointer", (double)l(ARGS), WANT); \
        check(#NAME, "typedef", (double)t(ARGS), WANT); \
        check(#NAME, "member", (double)NAME##_s.m(ARGS), WANT); \
        check(#NAME, "callback", (double)NAME##_cb(NAME), WANT); \
    }
#define P(...) __VA_ARGS__

/* a parameter K (argument ARG, seen by the function as VAL == N) before and after a float, a double and an int */
#define KIND(NAME, K, ARG, VAL, N) \
    CASE(int, NAME##_float, P(K, float x), P(ARG, gf), (VAL) * 100 + (int)(x * 2), (N) * 100 + 5) \
    CASE(int, NAME##_double, P(K, double x), P(ARG, gd), (VAL) * 100 + (int)(x * 2), (N) * 100 + 7) \
    CASE(int, NAME##_int, P(K, int x), P(ARG, gi), (VAL) * 100 + x, (N) * 100 - 6) \
    CASE(int, float_##NAME, P(float x, K), P(gf, ARG), (VAL) * 100 + (int)(x * 2), (N) * 100 + 5) \
    CASE(int, double_##NAME, P(double x, K), P(gd, ARG), (VAL) * 100 + (int)(x * 2), (N) * 100 + 7) \
    CASE(int, int_##NAME, P(int x, K), P(gi, ARG), (VAL) * 100 + x, (N) * 100 - 6)
#define RUN(NAME) NAME##_float_run(); NAME##_double_run(); NAME##_int_run(); \
    float_##NAME##_run(); double_##NAME##_run(); int_##NAME##_run()

KIND(k_int, int k, 9, k, 9)
KIND(k_char, signed char k, gc, k, -3)
KIND(k_ushort, unsigned short k, gs, k, 65535)
KIND(k_uint, unsigned k, gu, (int)(k >> 28), 15)
KIND(k_llong, long long k, gl, (int)(k >> 32), 2)
KIND(k_ullong, unsigned long long k, gull, (int)(k >> 60), 15)
KIND(k_bool, _Bool k, gb, k, 1)
KIND(k_flt, float k, 1.5f, (int)(k * 2), 3)
KIND(k_dbl, double k, 1.5, (int)(k * 2), 3)
KIND(k_inttd, Int k, 9, k, 9)
KIND(k_ulltd, Ull k, gull, (int)(k >> 60), 15)
KIND(k_enum, enum E k, E2, k, 7)
KIND(k_rec3, struct S3 k, s3, k.c[2], 3)
KIND(k_rec4, struct S4 k, s4, k.a, 4)
KIND(k_recf, struct F8 k, f8, (int)(k.b * 2), 3)
KIND(k_rec28, struct S28 k, s28, (int)k.a, 28)
KIND(k_rectd, Rec k, rec, k.a, 6)
KIND(k_union, union U k, u, k.a, 4)
KIND(k_unitd, Uni k, uni, k.a, 9)
KIND(k_recp, struct S28 *k, &s28, (int)k->a, 28)
KIND(k_rectdp, Rec *k, &rec, k->a, 6)
KIND(k_unip, union U *k, &u, k->a, 4)
KIND(k_enump, enum E *k, 0, k == 0, 1)
KIND(k_voidp, void *k, 0, k == 0, 1)
KIND(k_str, const char *k, "A", k[0], 65)
KIND(k_func, int (*k)(int), fn, k(4), 5)
KIND(k_functd, Fn k, fn, k(4), 5)

/* the other results, and floats on both sides of records and past the argument registers */
CASE(float, r_float, P(struct S28 s, float x), P(s28, gf), x + s.a, 30.5)
CASE(double, r_double, P(struct S4 s, float x), P(s4, 2.5f), x + s.a, 6.5)
CASE(double, r_conv, P(struct S4 s, float x), P(s4, gi), x + s.a, -2.0)
CASE(double, r_two, P(struct S4 s, float x, struct S28 r, float y), P(s4, gf, s28, 0.5f), x * 4 + y + s.a + r.a, 42.5)
CASE(float, r_mixed, P(int k, Rec s, float x, double y, float z), P(1, rec, gf, gd, 1.5f), x + y * 2 + z * 4 + k + s.a, 22.5)
CASE(double, r_stack, P(int a, int b, int c, struct S28 s, float x, int d, float y), P(1, 2, 3, s28, gf, 4, 0.5f),
     x + y * 2 + s.a + a + b + c + d, 41.5)

int main(void) {
    RUN(k_int); RUN(k_char); RUN(k_ushort); RUN(k_uint);
    RUN(k_llong); RUN(k_ullong); RUN(k_bool); RUN(k_flt);
    RUN(k_dbl); RUN(k_inttd); RUN(k_ulltd); RUN(k_enum);
    RUN(k_rec3); RUN(k_rec4); RUN(k_recf); RUN(k_rec28);
    RUN(k_rectd); RUN(k_union); RUN(k_unitd); RUN(k_recp);
    RUN(k_rectdp); RUN(k_unip); RUN(k_enump); RUN(k_voidp);
    RUN(k_str); RUN(k_func); RUN(k_functd); r_float_run();
    r_double_run(); r_conv_run(); r_two_run(); r_mixed_run();
    r_stack_run();
    printf("callback float parameters rows=%d bad=%d\n", rows, bad);
    return bad != 0;
}
