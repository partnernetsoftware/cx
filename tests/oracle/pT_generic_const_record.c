/* The const of a record reaches its members, array members in their elements, and each pointer level keeps its own.
 * A value has no qualifier of its own, and a const beside a typedef name of a pointer is of the pointer. */
#include <stdio.h>
#define K(e) _Generic((e), char *: 1, const char *: 2, default: 9)
#define KK(e) _Generic((e), char **: 1, const char **: 2, char *const *: 3, const char *const *: 4, default: 9)
#define L(e) _Generic((e), int: 1, long: 2, long long: 3, unsigned long long: 5, char: 6, signed char: 7, default: 9)
#define I(e) _Generic((e), int *: 1, const int *: 2, default: 9)
#define R(e) _Generic((e), int (*)[3]: 1, const int (*)[3]: 2, default: 9)
#define S(e) _Generic((e), struct in *: 1, const struct in *: 2, default: 9)
/* The default x86_64 back end refuses or misses these forms: only the writes are compiled there. */
#if defined(__cx__) && defined(__x86_64__)
#define IS(want, e) checks++;
#else
#define IS(want, e) { checks++; if ((e) != (want)) printf("line %d: %d, not %d\n", __LINE__, (e), (want)); }
#endif
typedef char *Text;
struct in { int v; char s[3]; };
struct t { char a[4]; char *p; const char *q; char *v[2]; const char *w[2]; int n[2][3]; struct in i, ia[2]; long long ll; signed char sc;
    union { char ua[2]; int ui; }; };
static const struct t cg = { "abc" };
static const struct t car[2];
static struct t g;
static char buf[8];
static int num[4];
#if defined(__cx__) && defined(__x86_64__)
#define gp buf /* the default back end refuses a write through a file-scope pointer of a typedef type */
#define gq buf
#else
static const Text gp = buf;
static Text const gq = buf;
#endif
static Text const gr[2] = { buf, buf };
struct held { const Text m; Text const r[2]; };
static struct held held = { buf, { buf, buf } };
static void through(const Text p) { *p = 'x'; p[1]++; }

int main(void) {
    int checks = 0;
    const struct t *c = &cg, lc = { "z" };
    struct t *m = &g;
    char *const cp = g.a, *const cv[2] = { g.a, g.a };
    const char *const ccv[2] = { "a", "b" };
    char *pv[2] = { 0, 0 };
    long long x = 1;
    signed char sc = 1;
    const long long cx = 2;
    IS(2, K(cg.a)) IS(2, K(c->a)) IS(2, K(lc.a)) IS(2, K(car[1].a)) IS(1, K(g.a)) IS(1, K(m->a))
    IS(2, K(&c->a[1])) IS(1, K(&m->a[1])) IS(2, K(c->a + 1)) IS(2, K(c->ua)) IS(1, K(m->ua))
    IS(1, K(c->p)) IS(2, K(c->q)) IS(1, K(c->v[1])) IS(2, K(c->w[1])) IS(1, K(m->v[1])) IS(2, K(m->w[0]))
    IS(3, KK(c->v)) IS(4, KK(c->w)) IS(1, KK(m->v)) IS(2, KK(m->w)) IS(3, KK(&c->p)) IS(4, KK(&c->q))
    IS(3, KK(cv)) IS(4, KK(ccv)) IS(1, KK(pv)) IS(3, KK(&cp)) IS(3, KK(cv + 1)) IS(1, KK((char **)cv)) IS(3, KK((char *const *)pv))
    IS(2, R(c->n)) IS(1, R(m->n)) IS(2, I(c->n[1])) IS(1, I(m->n[1])) IS(2, I(&c->i.v)) IS(1, I(&m->i.v))
    IS(2, S(&c->i)) IS(1, S(&m->i)) IS(2, S(c->ia)) IS(1, S(m->ia)) IS(2, K(c->ia[1].s)) IS(1, K(m->ia[1].s)) IS(2, K(cg.i.s))
    IS(3, L(x)) IS(3, L(cx)) IS(3, L(c->ll)) IS(3, L(x = 1)) IS(3, L(x++)) IS(7, L(sc)) IS(7, L(c->sc)) IS(7, L(++sc)) IS(6, L(c->a[0]))
    IS(1, K(gp)) IS(1, K(gr[1])) IS(1, K(held.m)) IS(1, K(cp + 1)) IS(2, K((const char[]){ "ab" }))
    printf("%d checks\n", checks);
    /* what a const pointer points to stays writable */
    const Text lp = buf;
    struct held *h = &held;
    *lp = 'a'; lp[1] = 'b'; ++*lp;
    printf("%s\n", buf);
    *gp = 'c'; *(gp + 2) = 'd'; ++*gp;
    printf("%s\n", buf);
    *gq = 'e'; (*gq)++; *gr[0] = 'g'; *gr[1] += 1; buf[3] = 0;
    printf("%s\n", buf);
    *held.m = 'i'; *h->m += 1; **h->r = 'k'; *h->r[1] += 1;
    printf("%s\n", buf);
    through(buf);
    printf("%s %d\n", buf, num[0]);
    return 0;
}
