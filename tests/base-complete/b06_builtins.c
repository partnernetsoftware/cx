#include <stdio.h>
#ifdef _MSC_VER
#include <intrin.h>
static int msvc_clz(unsigned int x) { int n = 0; while (!(x & 0x80000000u)) { x <<= 1; n++; } return n; }
static int msvc_ctz(unsigned int x) { int n = 0; while (!(x & 1u)) { x >>= 1; n++; } return n; }
static int msvc_pop(unsigned int x) { int n = 0; while (x) { n += (int)(x & 1u); x >>= 1; } return n; }
#endif
int main(void) {
#ifdef _MSC_VER
    int clz = msvc_clz(16u), ctz = msvc_ctz(16u), pop = msvc_pop(0x55aa55aau);
    volatile long v = 10;
    long old1 = _InterlockedCompareExchange(&v, 25, 10);
    long old2 = _InterlockedCompareExchange(&v, 99, 10);
#else
    int clz = __builtin_clz(16u);
    int ctz = __builtin_ctz(16u);
    int pop = __builtin_popcount(0x55aa55aau);
    int v = 10;
    int old1 = __sync_val_compare_and_swap(&v, 10, 25);
    int old2 = __sync_val_compare_and_swap(&v, 10, 99);
#endif
    printf("%d %d %d %ld %ld %ld\n", clz, ctz, pop, (long)old1, (long)old2, (long)v);
    return (clz == 27 && ctz == 4 && pop == 16 && old1 == 10 && old2 == 25 && v == 25) ? 0 : 1;
}
