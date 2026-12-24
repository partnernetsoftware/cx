/* Pointers that differ only in the sign of the integer they lead to convert with a warning in GCC (-Wpointer-sign), also
 * in a static initializer and in ?:. The enumerated type here is unsigned int. */
#include <stdio.h>
enum kind { K0, K1, K2 };
static enum kind one = K1;
static unsigned plain = 4000000000u;
static int neg = -2;
static signed char tiny = -3;
static unsigned long long big = 1ULL << 63;
struct holder { int *p; unsigned *q; };
static int *a = &one;
static int *b = &plain;
static enum kind *c = &neg;
static unsigned char *d = &tiny;
static long long *e = &big;
static struct holder h = {&one, &neg};
static int *list[] = {&one, &plain, 0};
static enum kind table[] = {K2, K1, K0};
static const int *t = table;
static enum kind *to = &one;
static int **deep = &to;
/* the enumerated type is compatible with unsigned int */
extern enum kind shared[];
extern unsigned shared[2];
unsigned shared[2] = {4000000000u, 1};
static int same(enum kind *p);
static int same(unsigned *p) { return p[0] > 5; }
int main(void) {
    static enum kind inner = K2;
    static int *local = &inner;
    enum kind x = K2;
    int i = 5, *p = x ? &x : &i, *q = i < 0 ? &x : &i;
    printf("%d %d %lld %d %lld\n", *a, *b, (long long)*c, *d, *e);
    printf("%d %lld %d %d %d\n", *h.p, (long long)*h.q, *list[0], *list[1], !list[2]);
    printf("%d %d %d %d\n", t[0], t[1], **deep, *local);
    printf("%d %d\n", *p, *q);
    printf("%d %d\n", same(shared), same(&x));
    *a = 2; *local = 1; **deep += 5;
    printf("%d %d\n", (int)one, (int)inner);
    return 0;
}
