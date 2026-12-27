/* What typeof of a function declares, with a star behind it.  Only the types: no call goes through the pointers. */
#include <stdio.h>
typedef int sum_of(int, int);
static int add(int a, int b) { return a + b; }
#define SUM(e) _Generic((e), sum_of *: 1, sum_of **: 2, sum_of ***: 3, default: 9)
int main(void) {
    sum_of *q = add, *const k = add;
    __typeof__(add) *a = add, **b = &q;
    __typeof__((add)) *c = add;
    __typeof__(*q) *d = add;
    __typeof__(**q) *e = add;
    __typeof__(*k) *f = add;
    __typeof__(&add) *g = &q;
    __typeof__(q) *h = &q;
    __typeof__(add == q ? q : q) *i = &q;
    printf("function %d %d %d %d %d %d\n", SUM(a), SUM(b), SUM(c), SUM(d), SUM(e), SUM(f));
    printf("address %d %d\n", SUM(&d), SUM(&f));
    printf("pointer %d %d %d\n", SUM(g), SUM(h), SUM(i));
    printf("association %d %d\n", _Generic(q, __typeof__(add) *: 1, default: 9), _Generic(&q, __typeof__(*q) **: 1, default: 9));
    return 0;
}
