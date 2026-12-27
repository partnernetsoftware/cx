// covers: C99-6.3.2.1
/* typeof of a function has the type of the function, not of the pointer that it becomes elsewhere: one more star is a
 * pointer to function. What is an object, an element or a pointer to a pointer behind a *, keeps its type and its
 * qualifiers. */
#include <stdio.h>

typedef int (*callback)(int);
typedef int function(int);
struct table { callback one; function *two; callback all[2]; const callback fixed; double (*real)(double, int); };

static int twice(int x) { return 2 * x; }
static int next(int x) { return x + 1; }
static double ratio(double x, int n) { return x / n; }
static const char *tail(const char *s, unsigned char n) { return s + n; }
static callback pick(int i) { return i ? twice : next; }
static callback global = twice, globals[2] = {twice, next};
static const callback constant = next;

#define KIND(p) _Generic(p, callback: 1, callback *: 2, const callback *: 3, default: 4)

static int through(callback f) { __typeof__(*f) *m = f; return (*m)(4); }
static int adjusted(function f) { __typeof__(*f) *m = f; __typeof__(f) n = m; return m(4) + (*n)(5); }

int main(void) {
    callback f = twice, list[2] = {twice, next}, *q = &f, **qq = &q;
    function *g = next;
    int (*spelled)(int) = twice;
    int wide = 258;
    const callback k = next;
    struct table t = {twice, next, {twice, next}, next, ratio}, *p = &t;

    __typeof__(*f) *a = twice;
    __typeof__(*g) *b = next;
    __typeof__(*spelled) *c = twice, *d[2] = {next, twice}, **e = d;
    printf("%d %d %d %d %d\n", (*a)(4), a(5), (*b)(4), (**c)(4), (*e[1])(6));
    printf("%d %d %d %d %d\n", KIND(a), KIND(&a), KIND(e), (int)(sizeof d / sizeof *d), a == twice);

    __typeof__(*list[1]) *h = next;
    __typeof__(**list) *i = twice;
    __typeof__(**q) *j = twice;
    __typeof__(***qq) *l = next;
    __typeof__(*p->all[0]) *m = twice;
    __typeof__(**globals) *n = next;
    __typeof__(*pick(1)) *o = twice;
    __typeof__((*(global))) *r = next;
    printf("%d %d %d %d %d %d %d %d\n", h(4), (*i)(4), j(4), (*l)(4), m(4), n(4), o(4), r(4));

    __typeof__(twice) *s = twice;
    __typeof__(*&next) *u = next;
    static __typeof__(twice) *v[] = {next, twice};
    __typeof__(*ratio) *w = ratio;
    __typeof__(tail) *x = tail;
    __typeof__(*t.real) *y = ratio;
    printf("%d %d %d %.2f %s %.2f\n", s(4), (*u)(4), v[1](4), w(3, 2), x("abcdef", wide), (*y)(9, 4));

    /* these are objects */
    __typeof__(f) aa = next;
    __typeof__(*list) bb = next;
    __typeof__(list[0]) *cc = &bb;
    __typeof__(*q) dd[2] = {twice, next};
    __typeof__(p->two) ee = twice;
    __typeof__(&twice) ff = next;
    __typeof__(f ? f : twice) gg = twice;
    aa = twice;
    printf("%d %d %d %d %d %d %d\n", aa(4), (*bb)(4), (*cc)(4), dd[1](4), ee(4), ff(4), gg(4));

    __typeof__(k) hh = twice;
    __typeof__(constant) ii = twice;
    __typeof__(p->fixed) jj = twice;
    __typeof__(*&k) kk = twice;
    __typeof__(*k) *ll = twice;
    __typeof__(_Generic(0, default: k)) nn = twice;
    __typeof__((&p[0])->fixed) oo = twice;
    __typeof__(q[0]) pp = twice;
    printf("%d %d %d\n", KIND(&nn), KIND(&oo), KIND(&pp));
    printf("%d %d %d %d %d %d %d\n", KIND(&hh), KIND(&ii), KIND(&jj), KIND(&kk), KIND(&ll), KIND(hh), KIND(&aa));
    printf("%d %d\n", _Generic(f, __typeof__(f): 1, default: 2), _Generic(f, __typeof__(*f) *: 1, default: 2));

    /* a declaration of a function */
    __typeof__(*f) next, *mm = next;
    printf("%d %d %d %d\n", next(4), mm(4), through(next), adjusted(twice));
    return 0;
}
