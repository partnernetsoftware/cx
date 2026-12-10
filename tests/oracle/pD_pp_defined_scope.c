#include <stdio.h>

#if defined NEVER_DEFINED
int wrong_branch_one;
#elif defined(NEVER_DEFINED_EITHER)
int wrong_branch_two;
#else
#define CHOSEN 7
#endif

#define ONE 1
#define TWO ONE
#define ZERO 0
#define FLAG
#define FN(x) (x)
#if !defined(FN) || \
    ZERO || !TWO || !defined(FLAG)
#error defined objects or values were lost
#endif

#if 0
#define LEAKED 1
/*
#endif
*/
const char *not_a_comment = "/*";
#if 1
#error dead nested branch was selected
#endif
#elif 0 || ONE
#define ACTIVE 3
#elif 1
#error a later elif ran after a selected branch
#else
#error else ran after a selected branch
#endif

#undef ONE
#undef FLAG
#ifndef ONE
#define LAST 5
#else
#error undef did not clear the macro
#endif
#if defined(LEAKED) || defined(FLAG) || UNDECLARED || TWO
#error inactive definition or undefined identifier became true
#endif

int main(void) {
    printf("%d %d %d\n", CHOSEN, ACTIVE, LAST);
    return 0;
}
