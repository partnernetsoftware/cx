// covers: C99-6.5.2.2 C99-6.5.16
#include <stdio.h>

struct Inner { int lo; int hi; };
union Entry { struct Inner pair; long other; };
static union Entry rotate(union Entry v) {
    union Entry r = { .pair = { v.pair.hi, v.pair.lo + 10 } };
    return r;
}

int main(void) {
    union Entry a = { .pair = { 2, 5 } };
    union Entry b = a;
    b = rotate(a);
    a.pair.lo = 9;
    printf("%d %d %d %d\n", a.pair.lo, a.pair.hi, b.pair.lo, b.pair.hi);
    return 0;
}
