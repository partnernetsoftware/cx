#include <stdio.h>

struct P { int a, b; };
union U { struct P p; int x; };
struct A { union U u, v; };

int main(void) {
    struct A a = {
        .u = {.p = {1, 9}, .x = 8, .p = {.b = 2}},
        .v = {.p = {4, 5}}
    };
    printf("%d %d %d %d\n", a.u.p.a, a.u.p.b, a.v.p.a, a.v.p.b);
    return 0;
}
