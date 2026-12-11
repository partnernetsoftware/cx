// covers: C99-6.10.1 C99-6.5.7 C99-6.5.15
#include <stdio.h>

#if (1ULL << 63) > 0 && ((1ULL << 63) >> 63) == 1
#define FIRST 19
#else
#define FIRST 3
#endif
#if 0 && (1 / 0)
#define SECOND 5
#elif (1 ? (5ULL << 32) : (1 / 0)) == 21474836480ULL
#define SECOND 23
#else
#define SECOND 13
#endif
int main(void) { printf("%d %d\n", FIRST, SECOND); return 0; }
