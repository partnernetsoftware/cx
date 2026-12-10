#include <stdio.h>

#define $N 5
#define ADD($x, y$) (($x) + (y$))
#define JOIN$(a, b) a##b
#define SAY$(a) #a
#define discard$ 99
#undef discard$
#ifdef discard$
#error dollar macro was not undefined
#endif

enum E$ { $index = $N, enum$ = $index + 1 };
static int return$(int x) { return x + 1; }

int main(void) {
    int JOIN$($, local) = ADD($index, enum$);
    goto $done;
    return 1;
$done:
    printf("%d %s\n", return$($local), SAY$($N));
    return 0;
}
