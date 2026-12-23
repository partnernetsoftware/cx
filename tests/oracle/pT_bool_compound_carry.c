/* A compound assignment to _Bool is computed in the common type of both
 * operands, then compared with zero: 1 + UINT_MAX is 0, not a carry bit. */
#include <stdio.h>
struct Box { char pad; _Bool m; char after; };
struct Outer { int k; struct Box in[2]; };
struct Bits { unsigned a : 3; _Bool f : 1; unsigned z : 4; };
static _Bool global, row[4];
static struct Box box;
static unsigned max = 4294967295u;

static int by_param(_Bool v) {
    v += max;
    return v;
}
static int by_static(void) {
    static _Bool v = 1;
    v += max;
    return v;
}

int main(void) {
    _Bool v = 1, a[2][3] = { { 1, 1, 1 }, { 1, 1, 1 } }, *p = &a[0][0], **pp = &p;
    volatile _Bool w = 1;
    struct Outer o = { 7, { { 'x', 1, 'y' }, { 'x', 1, 'y' } } }, *q = &o;
    struct Bits b = { 5, 1, 9 };
    int i = 1;
    double d;
    v += 4294967295u;
    printf("%d ", v);
    v = 1; printf("%d ", v += max);
    v = 1; d = v += max; printf("%g ", d);
    v = 1; printf("%s ", (v += max) ? "set" : "clear");
    global = 1; global += max;
    row[i] = 1; row[i] += max;
    box.m = 1; box.m += max;
    w += max;
    printf("%d %d %d %d %d %d\n", global, row[1], box.m, w, by_param(1), by_static());
    a[i][2] += max;
    *p += max;
    *++p += max;
    **pp = 1; **pp += max;
    printf("%d%d%d %d%d%d %d\n", a[0][0], a[0][1], a[0][2], a[1][0], a[1][1], a[1][2], (int)(p - a[0]));
    q->in[i].m += max;
    b.f += max;
    printf("%d %c%c %d %d %d\n", o.in[1].m, o.in[1].pad, o.in[1].after, b.a, b.f, b.z);
    /* Values that must stay nonzero, and every other operator. */
    v = 0; v += max; printf("%d", v);
    v = 1; v += 4294967295ul; printf("%d", v);
    v = 1; v += -1; printf("%d", v);
    v = 1; v -= max; printf("%d", v);
    v = 1; v -= 1u; printf("%d", v);
    v = 1; v *= max; printf("%d", v);
    v = 1; v *= 4294967296ul; printf("%d", v);
    v = 1; v /= 2u; printf("%d", v);
    v = 1; v %= max; printf("%d", v);
    v = 1; v &= 2u; printf("%d", v);
    v = 1; v |= max; printf("%d", v);
    v = 1; v ^= 1u; printf("%d", v);
    v = 1; v ^= 4294967296ul; printf("%d", v);
    v = 1; v <<= 30; printf("%d", v);
    v = 1; v >>= 1; printf("%d", v);
    v = 1; v += -1.0; printf("%d\n", v);
    return 0;
}
