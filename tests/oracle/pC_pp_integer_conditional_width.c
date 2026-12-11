// covers: C99-6.10.1 C99-6.5.5 C99-6.5.7 C99-6.5.8 C99-6.5.15
#include <stdio.h>

#if (1ULL << 63) > 0 && ((1ULL << 63) >> 63) == 1 && (1LL << 62) >= 4611686018427387904LL
#define WIDE 19
#else
#define WIDE 3
#endif
#if -1 < 0 && !(-1 < 0ULL) && !((1 ? -1 : 0ULL) < 0) && (1 ? -1 : 0ULL) > 2
#define RANK 23
#else
#define RANK 5
#endif
#if (1 ? 6 * 7 + 3 : 1 / 0) == 45 && (0 ? 1 % 0 : -17 / 3) == -5 && -17 % 3 == -2
#define TERNARY 29
#else
#define TERNARY 7
#endif
#if (0 && (1 / 0)) || (1 && ((2 + 3) << 2) <= 20 && ((1 << 2) >= 4))
#define SHORT 31
#else
#define SHORT 11
#endif
int main(void) { printf("%d %d %d %d\n", WIDE, RANK, TERNARY, SHORT); return 0; }
