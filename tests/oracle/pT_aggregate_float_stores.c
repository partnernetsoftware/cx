#include <stdio.h>

struct Vec { float x, y; };
struct Box { struct Vec lo, hi; double scale; };

static double pick(struct Box b) {
    return b.hi.x + b.scale;
}

int main(void) {
    struct Box b = {{1, 2}, {5, -6}, 0.5};
    printf("%g %g %g\n", b.hi.x, b.hi.y, pick(b));
    unsigned long n = 0xffffffffffffffffUL;
    struct Box *p = &b;
    double assigned = (p->scale = n);
    printf("%.0f %.0f\n", assigned, b.scale);
    p->hi.x = -3;
    struct Vec v = (struct Vec){-7, 8};
    printf("%g %g\n", v.x, v.y);
    printf("%g\n", b.hi.x);
    return 0;
}
