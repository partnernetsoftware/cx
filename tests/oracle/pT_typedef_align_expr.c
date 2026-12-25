/* __alignof__ of an expression next to typedefs with an alignment of their own: one never used, one in use.
   A multiplication is no dereference, and arithmetic does not keep the alignment of its left operand. */
#include <stdio.h>

typedef int Unused __attribute__((aligned(16)));
typedef long Wide __attribute__((aligned(32)));
struct F { char c; Wide m; long n; long *q; };
static long one(void) { return 1; }

#define P(...) printf("%s %d\n", #__VA_ARGS__, (int)__alignof__(__VA_ARGS__))

int main(void) {
    int i = 3, a[4] = {0}, *p = &i;
    P(i * 3); P(i*(*p)); P(*p); P(p[0]); P(a[1]); P(*a); P(-*p); P(*p * 2); P((*p)++); P(i ? *p : i); P((*p, 1));
    __typeof__(*p) t = 5;
    __typeof__(i * 2) u = 6;
    printf("%d %d\n", (int)sizeof t, t + u);

    Wide w = 7, *q = &w;
    struct F s = {0}, *r = &s;
    long l = 2;
    P(w); P(l * 3); P(*q * 3L); P(*q < 3); P(!*q); P(*q && 1); P((*q, 1L)); P((long)*q); P((char)*q); P(sizeof *q);
    P(r->m); P(r->n); P((*r).m); P(r[0].n); P(&*q); P(*q ? 1L : 2L); P(l << *q); P(l = 2);
    printf("%ld\n", *q + one());
    return 0;
}
