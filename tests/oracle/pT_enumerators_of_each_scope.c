/* An enumerator or an enumeration tag may be declared again in each inner scope (C99 6.2.1p4, 6.7p3): in a block, in a
 * parameter list, and in the statement of if and else, of a loop and of switch, which are blocks without braces too
 * (6.8.4p3, 6.8.5p5). */
#include <stdio.h>

enum E { A, B = 5, C };
enum { TOP = 2147483647 };
enum { FIRST = -2147483647 - 1, SECOND };
enum { X0, X1, X2 = X0 };
struct S { enum In { I1 = 7, I2 } k; int v; };

void apart1(enum PA { PX = 1 } x);
void apart2(enum PA { PX = 2 } x);
void apart3(enum E { A = 3 } x);
int (*list1)(enum Q { Q1 } a);
int (*list2)(enum Q { Q1 } a);

static int body(enum PB { PC = 4 } x) {
    {
        enum PB { PC = 9 };
        if (PC != 9) return -1;
    }
    return x == PC;
}

static int branch(int c) {
    if (c) c = (enum T { K = 3 })3 + K;
    else c = (enum T { K = 4 })4 + K;
    return c;
}

static int loops(void) {
    int i, n = 0;
    if ((enum T { K = 1 })1) n += (enum T { K = 2 })2 - K;
    for (i = (enum T { K = 1 })1; i < 3; i++) { enum T { K = 8 }; n += K; }
    for (i = 0; i < 2; i++) n += (enum T { K = 20 })20 + K;
    while (i--) n += (enum T { K = 300 })300 + K;
    do n += (enum T { K = 4000 })4000 + K; while (++i < 1);
    return n;
}

static int chosen(int n) {
    enum E { A = 24 };
    switch (n) {
        enum { K = 2 };
    case K: return 1;
    case A: return 2;
    default: { enum E { A = 7 }; return A; }
    }
}

int main(void) {
    enum E { A = 2 } inner = A;
    printf("%d %d %d %d %d\n", (int)inner, B, C, SECOND - FIRST, X2);
    printf("%d %d %d %d\n", body(4), branch(1), branch(0), loops());
    printf("%d %d %d %d\n", chosen(2), chosen(24), chosen(3), TOP == 2147483647);
    { struct S s = {I2, 1}; enum { I2 = 1 }; printf("%d %d\n", (int)s.k, I2); }
    return 0;
}
