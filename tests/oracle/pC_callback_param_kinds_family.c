/* Parameter kinds that name no complete type or decay: a pointer to an opaque record and its typedefs, a
 * typedef of an unnamed enumeration, an array of any rank or bound and its typedef, a function type.  Each stands before and after a float, a double
 * and an int in a function called directly, through a static and a local pointer, a typedef, a member and a
 * callback.  The x86_64 default backend refused such calls ("parameter type or count"). */
#include <stdio.h>

struct Q;
typedef struct T T;
typedef struct T *Tp;
typedef enum { X, Y, Z = 7 } En;
typedef int Arr[3];
typedef int Mat[2][3];
struct R { int a[2]; int b; };

static struct { int a; } hidden = {5};
static int arr[12] = {1, 2, 3};
static int mat[2][3] = {{1, 2, 3}, {4, 5, 6}};
static struct R recs[12] = {{{1, 2}, 3}, {{4, 5}, 8}};
static int num = 9;
static int *nums[2] = {&num, &num};
static struct Q *opaque[1] = {0};
static int fn(int a) { return a + 1; }
static float gf = 2.5f;
static double gd = 3.5;
static int gi = -6;

static int opaque_first(struct Q *e, int x) { return x + (e != 0); }
static int enum_first(En e, int x) { return e + x; }
static int call_opaque(int (*c)(struct Q *, int)) { return c(0, 2); }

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

KIND(k_opaque, struct Q *k, (struct Q *)&hidden, *(int *)k, 5)
KIND(k_opaquetd, T *k, (T *)&hidden, *(int *)k, 5)
KIND(k_opaqueptd, Tp k, (Tp)&hidden, *(int *)k, 5)
KIND(k_enumtd, En k, Z, k, 7)
KIND(k_array, int k[3], arr, k[2], 3)
KIND(k_arraytd, Arr k, arr, k[2], 3)
KIND(k_open, int k[], arr, k[1], 2)
KIND(k_bound, int k[sizeof(int[3])], arr, k[2], 3)
KIND(k_matrix, int k[2][3], mat, k[1][2], 6)
KIND(k_openmat, int k[][3], mat, k[1][0], 4)
KIND(k_mattd, Mat k, mat, k[1][1], 5)
KIND(k_row, int (*k)[3], mat, k[1][2], 6)
KIND(k_recs, struct R k[2], recs, k[1].b, 8)
KIND(k_recbound, struct R k[sizeof(int[3])], recs, k[1].a[1], 5)
KIND(k_ptrs, int *k[2], nums, *k[1], 9)
KIND(k_opaquepp, struct Q **k, opaque, k[0] == 0, 1)
KIND(k_function, int k(int), fn, k(4), 5)

int main(void) {
    int (*p)(En, int) = enum_first;
    check("opaque", "unnamed callback parameter", call_opaque(opaque_first), 2);
    check("enum", "unnamed pointer parameter", p(Y, 2), 3);
    RUN(k_opaque); RUN(k_opaquetd); RUN(k_opaqueptd); RUN(k_enumtd);
    RUN(k_array); RUN(k_arraytd);
    RUN(k_open); RUN(k_bound); RUN(k_matrix); RUN(k_openmat);
    RUN(k_mattd); RUN(k_row); RUN(k_recs); RUN(k_recbound);
    RUN(k_ptrs); RUN(k_opaquepp); RUN(k_function);
    printf("callback parameter kinds rows=%d bad=%d\n", rows, bad);
    return bad != 0;
}
