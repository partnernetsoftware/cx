#include <stdio.h>
#define SHIFT(n) (((n) + 1) << 2)
#define UNSIGNED_TOP (1ULL << 63)
#define NCOND 9
#if !defined(NCOND) || defined UNDEFINED
#define A 11
#elif 1 | 2 ^ 3 & 4
#define A 12
#else
#define A 13
#endif
#if (((-8 >> 1U) == -4) && ((UNSIGNED_TOP >> 62) == 2)) && \
    ((SHIFT(2) ^ (UNDEFINED | 4)) == 8)
#define B 21
#else
#define B 22
#endif
#if 0 && (1 << 64)
#define C 31
#elif 1 ? (UNDEFINED ? 0 : 6) : (1 >> 64)
#define C 32
#else
#define C 33
#endif
#if ((1 ? -8 : 0U) >> 63) == 1
#define D 41
#else
#define D 42
#endif
int main(void) { printf("%d %d %d %d\n", A, B, C, D); return 0; }
