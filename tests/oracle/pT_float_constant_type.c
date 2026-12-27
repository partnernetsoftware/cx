/* A constant with the suffix f has the type float where only its type is asked for, and __typeof__ of a _Bool is _Bool. */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
struct record { char pad; _Bool flag; };
#define KIND(e) _Generic((e), float: 1, double: 2, default: 3)

static _Bool truth = 1;

static void sizes(void) {
    printf("%d %d %d %d\n", (int)sizeof(1.0f), (int)sizeof 1.5e3f, (int)sizeof(-.5f), (int)sizeof((2.F)));
    printf("%d %d %d %d\n", (int)sizeof(1.0), (int)sizeof(1.0f * 2.0), (int)sizeof(1.0f + 1), (int)sizeof(0x1p0f));
    printf("%d %d %d\n", (int)sizeof(truth ? 1.0f : 2), (int)sizeof(truth ? 1.0f : 2.0), (int)sizeof(truth ? 2 : 1.0f));
}

static void kinds(void) {
    printf("%d %d %d %d\n", KIND(1.0f), KIND(-1.5e3F), KIND(((void)0, .5f)), KIND((1.0f)));
    printf("%d %d %d %d\n", KIND(1.0), KIND(1.0f * 2.0), KIND(1.0f + 1), KIND(!1.0f));
    printf("%d %d %d\n", KIND(truth ? 1.0f : 2), KIND(truth ? 1.0f : 2.0), KIND(truth ? 0x1p0f : 1.0f));
    printf("%d %d\n", _Generic((float *)0, const __typeof__(1.0f) *: 1, default: 2), _Generic((const float *)0, const __typeof__(1.0f) *: 1, default: 2));
}

static void objects(void) {
    float tenth = 0.1f;
    __typeof__(1.0f) a = 0.1, list[3] = {1.5f, 2.5f, 3.5f}, *p = list;
    static __typeof__(-1.0f) b = 0.1f;
    __typeof__(1.0) c = 0.1;
    p[1] = 9.5f;
    printf("%d %d %d %g %g\n", a == tenth, b == tenth, c == 0.1, (double)list[1], (double)list[2]);
    printf("%d %d %d %d\n", (int)sizeof a, (int)sizeof b, (int)sizeof c, (int)sizeof list);
}

static void copies(void) {
    float from[4] = {1.5f, 2.5f, 3.5f, 4.5f}, to[4] = {0, 0, 0, 0};
    float *heap = malloc(4 * sizeof(1.0f));
    if (!heap) exit(1);
    memcpy(heap, from, 4 * sizeof(1.0f));
    memcpy(to, heap, 2 * sizeof(1.0f));
    printf("%g %g %g %g\n", (double)to[0], (double)to[1], (double)to[2], (double)heap[3]);
    free(heap);
}

static void truths(void) {
    struct record r = {0, 1};
    _Bool *p = &truth;
    int two = 2, many = 256;
    double half = 0.5;
    __typeof__(truth) a = two;
    __typeof__(r.flag) b = half, c[2] = {0, 1};
    __typeof__(*p) d = many;
    static __typeof__(truth) e;
    __typeof__(p) q = &r.flag;
    c[0] = many;
    e = many;
    *q = many;
    printf("%d %d %d %d %d %d %d %d\n", a, b, c[0], c[1], d, e, r.flag, (int)sizeof a);
}

int main(void) {
    sizes();
    kinds();
    objects();
    copies();
    truths();
    return 0;
}
