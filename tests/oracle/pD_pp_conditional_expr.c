#include <stdio.h>

#define TEST 2
#define ALIAS TEST
#define NEGATIVE -7
#if ALIAS == 1
#error bad integer equality
#elif ALIAS == 2 && ALIAS != 1
#define PART 41
#else
#error bad elif
#endif

#if defined MISSING \
    ? 0 \
    : (defined(TEST) ? 0x100000000ULL : 0) == 4294967296UL
#define TERNARY 1
#else
#error bad nested conditional
#endif

#if (1 ? 0 : 1 ? 1 : 0) || (NEGATIVE != -7) || (1 == 2 == 0) != 1
#error bad precedence
#endif

#if (0xffffffffffffffffULL == -1) && (0 ? 0 : 0 ? 0 : 2) == 2
#define WIDE 1
#else
#error bad width
#endif

int main(void) {
    printf("%d\n", PART + TERNARY + WIDE);
    return 0;
}
