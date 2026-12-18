#include <stdio.h>

/* C99 6.10.1p3-4: #if operands are macro-expanded before evaluation; character
   constants are integer constants there. Each row records the branch taken. */
#define EMPTY
#define SUM 1+2
#define ADD(a, b) a + b
#define MUL(a, b) a * b
#define CHAIN Y + 1
#define Y 2 * Z
#define Z 3
#define SPACE ' '
#define NEST(x) ADD(x, SUM) * 2

static int bits;
#define ROW(n, ok) (bits |= (ok) << (n))

int main(void) {
#if 'A' == 65
    ROW(0, 1);
#endif
#if '\n' == 10 && '\0' == 0 && '\t' == 9 && '\\' == 92 && '\'' == 39 && '"' == 34
    ROW(1, 1);
#endif
#if '\x41' == 'A' && '\101' == 65 && '\7' == 7 && '\x7f' == 127
    ROW(2, 1);
#endif
#if SPACE == 32
    ROW(3, 1);
#endif
#if EMPTY + 1 > 0
    ROW(4, 1);
#endif
#if EMPTY 1
    ROW(5, 1);
#endif
#if -EMPTY 2 == -2
    ROW(6, 1);
#endif
#if SUM * 3 == 7
    ROW(7, 1);
#endif
#if ADD(1, 2) * 2 == 5
    ROW(8, 1);
#endif
#if CHAIN == 7
    ROW(9, 1);
#endif
#if defined(SUM) && SUM == 3 && defined EMPTY && !defined(MISSING)
    ROW(10, 1);
#endif
#if 0
#elif MUL(1 + 1, 3) == 4
    ROW(11, 1);
#endif
#if NEST(1) == 6
    ROW(12, 1);
#endif
#if MISSING_ID + EMPTY 4 == 4
    ROW(13, 1);
#endif
#if SUM == 3 ? 'a' < 'b' : 0
    ROW(14, 1);
#endif
#if ('\377' < 0) == ((char)-1 < 0)
    ROW(15, 1);
#endif
    printf("%d\n", bits);
    return 0;
}
