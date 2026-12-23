/* Compound assignment through a stepped pointer uses the element's own type:
 * eight-byte integers convert floating operands, unsigned results stay unsigned
 * and pointer elements move by whole objects. */
#include <stdio.h>
static unsigned long *gp;
static long param(long *p, double d) {
    long r = (*++p += d);
    return r * 10 + (*--p -= 1);
}
int main(void) {
    long l[3] = { 1, 5, 1 }, *lp = l;
    long long ll[3] = { 9, 8, 7 }, *llp = ll + 2;
    unsigned long u[2] = { 1, 0x8000000000000005UL }, *up = u;
    int a[4] = { 10, 20, 30, 40 };
    int *v[2] = { a, a + 1 }, **q = v;
    const char *s[2] = { "abc", "defg" }, **sp = s;
    double z;
    *++lp += 1.5f;
    printf("%ld ", l[1]);
    *lp++ -= 2.5;
    printf("%ld %ld\n", l[1], *lp);
    *--llp += 2.75;
    printf("%lld %lld\n", ll[1], *llp);
    z = (*++up += 7);
    printf("%.0f\n", z);
    up = u;
    a[3] = (*++up += 1) > 5;
    printf("%d %lu\n", a[3], u[1]);
    a[3] = 40;
    up = u;
    printf("%lu\n", (*++up += 1) / 2);
    gp = u;
    printf("%.0f\n", (double)(*++gp |= 2));
    *++q += 1;
    printf("%d %d\n", **q, (int)(v[1] - a));
    *q -= 2;
    printf("%d\n", **q);
    *++sp += 2;
    printf("%s\n", s[1]);
    lp = l;
    *++lp *= 3;
    printf("%ld ", l[1]);
    *lp <<= 2;
    *(l + 1) %= 7;
    printf("%ld\n", l[1]);
    l[0] = 4;
    l[1] = 6;
    printf("%ld\n", param(l, 1.5));
    return 0;
}
