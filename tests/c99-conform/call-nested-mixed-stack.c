// covers: C99-6.5.2.2
#include <stdio.h>
struct Inner { double v; int tag; };
struct Outer { struct Inner inner; int n; };
static struct Outer combine(struct Outer value, int i, float f, const int *p,
                            double d, int j, int k, int l, int m, int n) {
    value.inner.v += f + 2*d;
    value.inner.tag += *p + 3*j + 5*l + 7*n;
    value.n += i + 2*k + 4*m;
    return value;
}
int main(void) {
    int arg = 17;
    struct Outer input = {{1.5, 2}, 7};
    struct Outer out = combine(input, 3, 1.25f, &arg, 2.5, 5, 7, 11, 13, 19);
    printf("%.2f %d %d / %.2f %d %d\n", out.inner.v, out.inner.tag, out.n,
           input.inner.v, input.inner.tag, input.n);
    return 0;
}
