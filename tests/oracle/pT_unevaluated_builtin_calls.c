/* The compiler functions: the type of a call that is not evaluated is the declared result type of the function, in sizeof,
 * _Generic, a conditional, arithmetic and a pointer difference.  Nothing here is called. */
#include <stdio.h>
#define INTEGER(e) printf("%d %d %d %d %d %d %s\n", (int)sizeof(e), (int)sizeof((e) + 1), (int)sizeof(-(e)), (int)sizeof(1 ? 0 : (e)), \
    (int)sizeof((0, (e))), _Generic((e) + 1, int: 1, unsigned: 2, long: 3, unsigned long: 4, default: 5), #e);
#if defined(__APPLE__) && !defined(__cx__) /* clang returns the uint64_t of macOS, unsigned long long */
#define __builtin_bswap64(x) ((unsigned long)__builtin_bswap64(x))
#endif
#define SMALL(e) printf("%d %d %s\n", (int)sizeof(e), (int)sizeof((e) + 1), #e);
static void see(int n, long l, unsigned long u) {
    INTEGER(__builtin_clz(1u))
    INTEGER(__builtin_clzl(1ul))
    INTEGER(__builtin_clzll(1ull))
    INTEGER(__builtin_ctz(1u))
    INTEGER(__builtin_ctzl(1ul))
    INTEGER(__builtin_ctzll(1ull))
    INTEGER(__builtin_popcount(1u))
    INTEGER(__builtin_popcountl(1ul))
    INTEGER(__builtin_popcountll(1ull))
    SMALL(__builtin_add_overflow(n,n,&n))
    SMALL(__builtin_sub_overflow(n,n,&n))
    SMALL(__builtin_mul_overflow(n,n,&n))
    SMALL(__builtin_sadd_overflow(n,n,&n))
    SMALL(__builtin_ssubl_overflow(l,l,&l))
    SMALL(__builtin_umull_overflow(u,u,&u))
    INTEGER(__builtin_bswap64(1))
    INTEGER(__builtin_bswap32(1))
    INTEGER(__builtin_bswap16(1))
}

int main(void) {
    see(0, 0, 0);
    return 0;
}
