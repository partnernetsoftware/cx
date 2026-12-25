/* An integer added to or taken from a pointer to a function pointer keeps the type of the function in an operand
 * that is not evaluated. */
#include <stdio.h>

typedef int (*FP)(int);
typedef double (*FD)(double);
static int inc(int x) { return x + 1; }
static int dbl(int x) { return x * 2; }
static double half(double x) { return x / 2; }
static FP tab[2] = {inc, dbl}, *q = tab;
static FD reals[2] = {half, half}, *r = reals;
static FP const fixed[2] = {inc, dbl};
static void *any = tab;
static struct { FP t[2], *u; } rec = {{inc, dbl}, tab};

#define STEP(p) _Generic((p), FP *: 1, FD *: 2, default: 0)
#define KIND(p) _Generic((p), void *: 1, const void *: 2, default: 0)
#define ITEM(p) _Generic((p), FP: 1, FD: 2, default: 0)

int main(void) {
    FP *w = tab;
    printf("%d %d %d %d %d\n", STEP(q + 1), STEP(1 + q), STEP(q - 1), STEP(tab + 1), STEP(w + 1));
    printf("%d %d %d %d\n", STEP(r + 1), STEP(1 + r), STEP(rec.t + 1), STEP(rec.u + 1));
    printf("%d %d %d %d\n", ITEM(*(q + 1)), ITEM(*(1 + q)), ITEM(*(r + 1)), ITEM((q + 1)[0]));
    printf("%d %d\n", _Generic(q - tab, FP *: 1, long: 2, default: 0), _Generic(q == tab, int: 1, default: 0));
    /* a comma, a branch, the index first */
    printf("%d\n", STEP((0, q + 1)));
    printf("%d %d %d\n", STEP(q ? q + 1 : q), STEP(q ? 0 : q + 1), _Generic(q ? (void *)q : q + 1, void *: 1, default: 0));
    /* void * and a pointer to an object that leads to a function pointer, in both orders: void * */
    printf("%d %d %d %d\n", KIND(q ? q : any), KIND(q ? any : q), KIND(q ? tab : any), KIND(q ? any : tab + 1));
    printf("%d %d %d %d\n", KIND(q ? &fixed[0] : any), KIND(q ? any : fixed), KIND(q ? &tab : any), KIND(q ? any : &tab));
    printf("%d %d\n", (int)sizeof(q ? q : any), (q ? any : q) == (void *)tab);
    /* a null pointer constant takes the type of the other side, a pointer to a function too */
    printf("%d %d %d %d\n", STEP(q ? q : (void *)0), STEP(q ? (void *)0 : q), ITEM(q ? tab[0] : (void *)0), ITEM(q ? (void *)0 : tab[0]));
    printf("%d %d %d %d\n", ITEM(q ? inc : (void *)0), ITEM(q ? (void *)0 : inc), ITEM(q ? inc : 0), ITEM(q ? 0 : inc));
    printf("%d %d %d\n", ITEM(1[q]), ITEM(1[tab]), ITEM(1[q + 1]));
    printf("%d %d %d\n", ITEM(*fixed[1]), ITEM(*(fixed[1])), ITEM(*tab[1]));
    printf("%d %d %d\n", STEP(++w), STEP(w--), STEP(--w));
    printf("%d %d %d\n", (int)sizeof(q + 1), (int)sizeof *(q + 1), (int)sizeof(q ? (void *)q : q + 1));
    /* declarations that take the type of such a sum */
    {
        FP *a = q;
        __typeof__(q + 1) *b = &a;
        __typeof__(*(q + 1)) c = dbl;
        struct { __typeof__(*(q + 1)) z, *y; } s = {inc, 0};
        s.y = &s.z;
        printf("%d %d %d %d\n", *b == q, c(4), *s.y == inc, (*s.y)(4));
    }
    return 0;
}
