/* An association is __typeof__ with something behind it: qualifiers, and stars behind an array. */
#include <stdio.h>
#define IS(e, T) _Generic((e), T: 1, default: 0)
int n = 1, a[3], *ip; const int cn = 2, ca[3] = {1}; volatile int vn; int *const cip = 0; int *ap[2]; struct r { int k; } ra[2]; int aa[2][3];
int main(void) {
    int la[4] = {0};
    printf("%d %d %d\n", IS(&cn, __typeof__(n) const *), IS(&n, __typeof__(n) const *), IS(&vn, __typeof__(n) volatile *));
    printf("%d %d %d\n", IS(&cip, __typeof__(ip) const *), IS(&ip, __typeof__(ip) const *), IS(&ip, __typeof__(ip) *));
    printf("%d %d %d\n", IS(&a, __typeof__(a) *), IS(&la, __typeof__(la) *), IS(&la, __typeof__(a) *));
    printf("%d %d %d\n", IS(&ca, const __typeof__(a) *), IS(&ca, __typeof__(a) const *), IS(&ca, __typeof__(a) *));
    printf("%d %d %d\n", IS(&ap, __typeof__(ap) *), IS(&ap, __typeof__(a) *), IS(&ra, __typeof__(ra) *));
    printf("%d %d %d\n", IS(aa, __typeof__(a) *), IS(&aa[0], __typeof__(aa[0]) *), IS(&a, __typeof__(a) **));
    printf("%d\n", (int)sizeof la);
    return 0;
}
