// covers: C99-6.10.1
#include <stdio.h>
#define LEVEL 3
#define TEST(x) (((x) << 1) + 1)
#if UNKNOWN
#define ANSWER 10
#elif TEST(LEVEL) == 7 && (defined(LEVEL) || UNKNOWN)
#undef LEVEL
#if LEVEL || (UNKNOWN ? 2 : 0)
#define ANSWER 20
#elif !defined LEVEL && TEST(2) == 5
#define ANSWER 31
#else
#define ANSWER 40
#endif
#else
#define ANSWER 50
#endif
int main(void) { printf("%d\n", ANSWER); return 0; }
