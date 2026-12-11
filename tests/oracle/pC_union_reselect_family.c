#include <stdio.h>

struct P { int a, b; };
union U { struct P p; int x; };
struct A { union U u, v; };
union S { long long w; int x; };
struct B { union S s; int tail; };

int main(void) {
    struct A a = {
        .u = {.p = {1, 9}, .x = 8, .p = {.b = 2}},
        .v = {.p = {4, 5}}
    };
    struct B b = {
        .s = {.w = 0x1122334455667788LL, .x = 42},
        .tail = 7
    };
    printf("%d %d %d %d\n", a.u.p.a, a.u.p.b, a.v.p.a, a.v.p.b);
    printf("%lld %d %d\n", b.s.w, b.s.x, b.tail);
    return 0;
}
