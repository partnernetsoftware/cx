/* oracle: the __builtin_*_overflow functions return _Bool, which sizeof and
 * _Generic can see, and an unevaluated call does not run. */
#include <stdio.h>

#define IS_BOOL(e) _Generic((e), _Bool: 1, int: 2, default: 3)

int main(void) {
    int r = 7;
    long l = 7;
    long long ll = 7;
    unsigned u = 7;
    unsigned long ul = 7;
    unsigned long long ull = 7;
    printf("%d %d %d\n", (int)sizeof __builtin_sadd_overflow(1, 2, &r), (int)sizeof(__builtin_usubll_overflow(1, 2, &ull)),
           (int)sizeof(__builtin_mul_overflow(1, 2, &r)));
    printf("%d %d %d\n", IS_BOOL(__builtin_smull_overflow(1, 2, &l)), IS_BOOL(__builtin_uaddl_overflow(1, 2, &ul)),
           IS_BOOL(__builtin_add_overflow(1, 2, &r)));
    printf("%d %d %d\n", IS_BOOL(__builtin_ssubll_overflow(1, 2, &ll)), IS_BOOL(__builtin_umul_overflow(1, 2, &u)),
           IS_BOOL(__builtin_sub_overflow(1, 2, &r)));
    printf("%d %ld %lld %u %lu %llu\n", r, l, ll, u, ul, ull);
    /* it promotes to int in arithmetic */
    printf("%d %d\n", (int)sizeof(+__builtin_add_overflow(1, 2, &r)), -__builtin_uadd_overflow(4294967295u, 1u, &u));
    printf("%d %d %u\n", __builtin_add_overflow(2147483647, 1, &r), __builtin_mul_overflow(3, 5, &l), u);
    printf("%ld\n", l);
    return 0;
}
