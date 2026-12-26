/* CX extension, not C99: 7.13.1.1p4 allows setjmp only in the forms of pC_setjmp_standard_forms.c. */
/* setjmp in a statement expression: the operands of the enclosing expression are kept, the objects of the statement
 * expression are not touched, so a volatile one has the value of the code before longjmp. */
#include <stdio.h>
#include <setjmp.h>
/* The result goes to an object with a name first: setjmp in a store to an element, a member or through a pointer is refused
 * (tools/check-setjmp-forms.cx). */
#define STORE(x, v) do { int r_ = (v); x = r_; } while (0)
static jmp_buf jb;
static int ga[4];
static int id(int x) { return x; }
static void go(int v) { longjmp(jb, v); }
static int assigned(int k) {
    int v = 0;
    v = ({ volatile int n = 1; STORE(ga[k], setjmp(jb)); if (n < 5) { n += 2; go(n); } ga[k] * 9 + n - 2; });
    return v;
}
static int pending(int k) {
    ga[id(k)] = 3 + ({ volatile int n = 1; STORE(ga[2], setjmp(jb)); if (n < 9) { n += 4; go(id(n) + id(n)); } ga[2] * 100 + n; });
    return ga[k];
}
static int two(int k) {
    ga[id(k) + 1] = ({ volatile long a = 7; volatile int b = 2; int r; r = setjmp(jb); if (a < 100) { a *= 5; b++; go(r + 1); } (int)a + b * 1000 + r; });
    return ga[k + 1];
}
/* more than 64 words of the enclosing expression wait outside of the braces */
static volatile int w[8] = {5, 6, 7, 8, 9, 10, 11, 12};
#define D5(x) (w[1] - (w[2] - (w[3] - (w[4] - (w[5] - x)))))
#define D25(x) D5(D5(D5(D5(D5(x)))))
static volatile int turn;
static void back(void) { if (++turn < 3) { w[7] = D25(D25(D25(D25(turn)))) * 0 + 12; go(turn); } }
static int outside(int k) { turn = 0; int v = D25(D25(D25(({ int r = setjmp(jb); r * 10 + k; })))); back(); return v; }
static int both(int k) {
    turn = 0;
    int v = D25(D25(D25(({ int r; { r = 2; } r = D25(D25(D25(setjmp(jb)))); r * 10 + k; }))));
    back();
    return v;
}
int main(void) {
    printf("%d\n", assigned(1));
    printf("%d\n", pending(1));
    printf("%d\n", two(1));
    printf("%d\n", outside(1));
    printf("%d\n", both(1));
    return 0;
}
