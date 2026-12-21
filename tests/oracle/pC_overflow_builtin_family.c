/* Type-generic __builtin_{add,sub,mul}_overflow: every operand type crossed with
 * every operand type and every result type, over boundary values of each width. */
#include <stdio.h>
#include <limits.h>
#include <stdint.h>

typedef signed char t0;
typedef unsigned char t1;
typedef short t2;
typedef unsigned short t3;
typedef int t4;
typedef unsigned int t5;
/* Use intptr_t/uintptr_t (64-bit on both LP64 cx and LLP64 Windows host cc)
 * instead of long/unsigned long, which differ in width between LP64 and LLP64. */
typedef intptr_t t6;
typedef uintptr_t t7;
typedef long long t8;
typedef unsigned long long t9;

static const unsigned long long V[] = {
    0ULL, 1ULL, 2ULL, 0x7fULL, 0x80ULL, 0xffULL, 0x7fffULL, 0x8000ULL, 0xffffULL,
    0x7fffffffULL, 0x80000000ULL, 0xffffffffULL, 0x7fffffffffffffffULL,
    0x8000000000000000ULL, 0xffffffffffffffffULL, 0xfffffffffffffffeULL,
    0x123456789ULL, 0xffffff80ULL
};
#define NV (int)(sizeof V / sizeof V[0])

static unsigned long long h = 1469598103934665603ULL;
static void mix(unsigned long long x) { h = (h ^ x) * 1099511628211ULL; }

#define R(A, B, T, OP) { T r = 0; int ov = __builtin_##OP##_overflow((A)va, (B)vb, &r); \
    mix((unsigned long long)ov); mix((unsigned long long)r); }
#define RS(A, B, OP) R(A, B, t0, OP) R(A, B, t1, OP) R(A, B, t2, OP) R(A, B, t3, OP) \
    R(A, B, t4, OP) R(A, B, t5, OP) R(A, B, t6, OP) R(A, B, t7, OP) R(A, B, t8, OP) R(A, B, t9, OP)
#define FN(A, B) static void f_##A##_##B(void) { \
    for (int x = 0; x < NV; x++) for (int y = 0; y < NV; y++) { \
        unsigned long long va = V[x], vb = V[y]; \
        RS(A, B, add) RS(A, B, sub) RS(A, B, mul) } \
    printf("%s %s %llx\n", #A, #B, h); }
#define ROW(A) FN(A, t0) FN(A, t1) FN(A, t2) FN(A, t3) FN(A, t4) \
    FN(A, t5) FN(A, t6) FN(A, t7) FN(A, t8) FN(A, t9)
ROW(t0) ROW(t1) ROW(t2) ROW(t3) ROW(t4) ROW(t5) ROW(t6) ROW(t7) ROW(t8) ROW(t9)
#define CALL(A) f_##A##_t0(); f_##A##_t1(); f_##A##_t2(); f_##A##_t3(); f_##A##_t4(); \
    f_##A##_t5(); f_##A##_t6(); f_##A##_t7(); f_##A##_t8(); f_##A##_t9();

struct S { short s; unsigned u; };
static long long g_ll;

int main(void) {
    CALL(t0) CALL(t1) CALL(t2) CALL(t3) CALL(t4) CALL(t5) CALL(t6) CALL(t7) CALL(t8) CALL(t9)
    /* Each operand and the result pointer are evaluated exactly once. */
    long long i = (long long)INT_MAX - 1;
    int n = 0, out[4] = {0, 0, 0, 0};
    int o1 = __builtin_add_overflow(i++, 1, &out[n++]);
    int o2 = __builtin_add_overflow(i++, 1, &out[n++]);
    printf("once %d %d %d %d %lld %d\n", o1, o2, out[0], out[1], i, n);
    /* Members, globals and constant operands. */
    struct S s = {SHRT_MAX, 0u};
    int o3 = __builtin_mul_overflow(s.s, 3, &s.s);
    int o4 = __builtin_sub_overflow(s.u, 1, &s.u);
    int o5 = __builtin_mul_overflow(LLONG_MIN, -1LL, &g_ll);
    int o6 = __builtin_add_overflow(-5, 5u, &g_ll);
    printf("member %d %d %d %u\n", o3, o4, s.s, s.u);
    printf("global %d %d %lld\n", o5, o6, g_ll);
    if (__builtin_sub_overflow(0, 1, &s.u)) printf("cond %u\n", s.u);
    return 0;
}
