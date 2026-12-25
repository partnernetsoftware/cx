// covers: C99-7.13
/* setjmp only where C99 7.13.1.1p4 allows it: the whole controlling expression of a selection or iteration statement, one
 * operand of a comparison with an integer constant expression that is one, the operand of ! that is one, or an expression
 * statement, also cast to void. */
#include <stdio.h>
#include <setjmp.h>

static jmp_buf j;
static volatile int n, turns;
static void back(int v) { n++; longjmp(j, v); }

int main(void)
{
    if (setjmp(j)) printf("if %d\n", n);
    else back(5);

    n = 0;
    if (setjmp(j) == 0) back(7);
    printf("equal %d\n", n);
    n = 0;
    if (setjmp(j) != 7) back(n ? 7 : 3);
    printf("not equal %d\n", n);
    n = 0;
    if (2 > setjmp(j)) back(n + 1);
    printf("greater %d\n", n);
    n = 0;
    if (setjmp(j) >= 1 + 1) printf("at least %d\n", n);
    else back(n + 1);

    n = 0;
    if (!setjmp(j)) back(1);
    printf("not %d\n", n);

    n = 0;
    switch (setjmp(j)) {
    case 0: back(2); break;
    case 2: printf("two %d\n", n); back(9); break;
    default: printf("other %d\n", n);
    }

    n = 0;
    while (setjmp(j) < 3) back(n + 1);
    printf("while %d\n", n);
    n = 0;
    while (!setjmp(j)) back(4);
    printf("while not %d\n", n);
    n = 0;
    turns = 0;
    do turns++; while (setjmp(j) == 9);
    if (n < 2) back(n ? 3 : 9);
    printf("do %d %d\n", n, turns);
    n = 0;
    for (; setjmp(j) != 2; ) back(n + 1);
    printf("for %d\n", n);

    n = 0;
    setjmp(j);
    if (n < 3) back(n + 1);
    printf("statement %d\n", n);
    n = 0;
    (void)setjmp(j);
    if (n < 3) back(n + 1);
    printf("void %d\n", n);
    return 0;
}
