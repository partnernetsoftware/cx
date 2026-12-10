#include <stdio.h>

typedef struct Ops {
    int (*add)(int a, int b);
    int (*mul)(int a, int b);
    int (*tri)(int a, int b, int c);
} Ops;

typedef struct Engine {
    Ops direct;
    Ops *ptr;
} Engine;

static int fn_add(int a, int b) { return a + b; }
static int fn_mul(int a, int b) { return a * b; }
static int fn_tri(int a, int b, int c) { return a * 100 + b * 10 + c; }

int main(void) {
    Ops ops;
    ops.add = fn_add;
    ops.mul = fn_mul;
    ops.tri = fn_tri;

    Engine eng;
    eng.direct.add = fn_add;
    eng.direct.mul = fn_mul;
    eng.direct.tri = fn_tri;
    eng.ptr = &ops;

    Ops *p = &ops;
    Engine *ep = &eng;

    int r1 = ops.add(3, 4);
    int r2 = p->mul(5, 6);
    int r3 = eng.direct.tri(1, 2, 3);
    int r4 = eng.ptr->add(10, 20);
    int r5 = eng.ptr->tri(4, 5, 6);
    int r6 = ep->ptr->mul(7, 8);
    printf("%d %d %d %d %d %d\n", r1, r2, r3, r4, r5, r6);
    return 0;
}
