// covers: C99-6.3.1.1
#include <stdio.h>

static _Bool nonempty(const int *p) { return p; }
static _Bool transform(_Bool value, int x) { return value ? x : 0; }

int main(void) {
    int x = 3;
    _Bool a = transform(-9, -5);
    _Bool b = transform(0, 11);
    _Bool c = transform(nonempty(&x), 0);
    _Bool d = transform(nonempty(0), 7);
    printf("%d %d %d %d %d\n", a, b, c, d, nonempty(&x));
    return 0;
}
