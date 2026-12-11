// covers: C99-6.5.2.2 C99-6.5.16
#include <stdio.h>

struct Inner { int id; };
struct Outer { struct Inner inner; int values[2]; };
static struct Outer create(int n) {
    struct Outer r = {{n}, {n + 1, n + 2}};
    return r;
}

int main(void) {
    struct Outer (*make)(int) = create;
    struct Outer a = {{0}, {0, 0}};
    struct Outer b = a;
    b = a = make(9);
    a.values[1] += 4;
    printf("%d %d %d %d\n", a.inner.id, b.values[0], a.values[1], b.values[1]);
    return 0;
}
