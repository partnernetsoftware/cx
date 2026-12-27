/* 400 structures, then 200 function-pointer types, declared before any is used: the table of records grows among the
 * signatures, and each must still convert its int argument to double (C99 6.5.2.2p7). */
#include <stdio.h>

#define TEN(m, n) m(n##0) m(n##1) m(n##2) m(n##3) m(n##4) m(n##5) m(n##6) m(n##7) m(n##8) m(n##9)
#define HUNDRED(m, n) \
    TEN(m, n##0) TEN(m, n##1) TEN(m, n##2) TEN(m, n##3) TEN(m, n##4) \
    TEN(m, n##5) TEN(m, n##6) TEN(m, n##7) TEN(m, n##8) TEN(m, n##9)

#define RECORD(n) struct s##n { int member; };
#define POINTER(n)                                                                \
    static int take##n(struct s##n *p, double v) { return p ? 0 : (int)(v * 4); } \
    static int (*const call##n)(struct s##n *, double) = take##n;
#define CHECK(n) if (call##n(0, 1##n) != 4 * 1##n) wrong++;

HUNDRED(RECORD, 1)
HUNDRED(RECORD, 2)
HUNDRED(RECORD, 3)
HUNDRED(RECORD, 4)
HUNDRED(POINTER, 1)
HUNDRED(POINTER, 2)

int main(void) {
    int wrong = 0;
    HUNDRED(CHECK, 1)
    HUNDRED(CHECK, 2)
    printf("%d %d %d\n", wrong, call100(0, 3), call299(0, 5));
    return wrong != 0;
}
