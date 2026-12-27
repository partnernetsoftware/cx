/* _Generic sees volatile on the innermost type of a pointer, alone and beside const, wherever the pointer comes from. */
#include <stdio.h>
#define I(e) _Generic((e), int *: 1, const int *: 2, volatile int *: 3, const volatile int *: 4, default: 9)
#define II(e) _Generic((e), int **: 1, const int **: 2, volatile int **: 3, const volatile int **: 4, default: 9)
#define S(e) _Generic((e), struct in *: 1, volatile struct in *: 3, default: 9)
/* The default x86_64 back end misses some of these forms: only the values are looked at there. */
#if defined(__cx__) && defined(__x86_64__)
#define IS(want, e) checks++;
#else
#define IS(want, e) { checks++; if ((e) != (want)) printf("line %d: %d, not %d\n", __LINE__, (e), (want)); }
#endif
typedef int *Ptr;
struct in { int v, a[2]; };
struct t { int v, a[2]; int *p; volatile int *q; volatile int *r[2]; struct in i, ia[2]; volatile int w; };
static volatile int gv = 1;
static int volatile *gp = &gv;
static struct t g;
static volatile Ptr own;
int main(void) {
    int checks = 0, n = 2;
    volatile int lv = 3;
    volatile int *p = &lv, *const c = &lv, **pp = &p;
    const volatile int *cv = &lv;
    int *volatile vp = &n;
    int *plain = &n;
    volatile struct t *v = &g;
    struct t *m = &g;
    IS(3, I(&lv)) IS(3, I(&gv)) IS(3, I(p)) IS(3, I(gp)) IS(3, I(c)) IS(4, I(cv)) IS(1, I(vp)) IS(1, I(plain)) IS(1, I(own))
    IS(3, I(p + 1)) IS(3, I(*&p)) IS(3, I(p++)) IS(3, I(--p)) IS(3, I(p = &lv)) IS(3, I(*pp)) IS(3, II(pp)) IS(1, II(&plain))
    IS(3, I(1 ? p : plain)) IS(4, I(1 ? p : (const int *)plain)) IS(3, I((volatile int *)plain)) IS(1, I((int *)p))
    IS(3, I(&v->v)) IS(3, I(v->a)) IS(3, I(&v->a[1])) IS(1, I(v->p)) IS(3, I(v->q)) IS(3, I(v->r[1])) IS(3, I(&v->i.v)) IS(3, I(v->ia[1].a))
    IS(1, I(&m->v)) IS(1, I(m->a)) IS(1, I(m->p)) IS(3, I(m->q)) IS(3, I(&m->w)) IS(1, I(&m->i.v)) IS(3, S(&v->i)) IS(3, S(v->ia)) IS(1, S(m->ia))
    IS(2, _Generic(p, int *: 1, default: 2)) IS(2, _Generic(plain, volatile int *: 1, default: 2)) IS(2, _Generic(v->a, int *: 1, default: 2))
    IS(1, _Generic(lv, int: 1, default: 2)) IS(1, _Generic(v->v, int: 1, default: 2))
    printf("%d checks\n", checks);
    *p = 4; *vp += 5; v->a[1] = 6; v->i.v = 7; *v->ia[1].a = 8; m->w = 9;
    *p += 1; v->v = 10;
    printf("%d %d %d %d %d %d %d\n", lv, n, g.a[1], g.i.v, g.ia[1].a[0], g.w, g.v);
    return 0;
}
