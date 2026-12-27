/* typeof of a function names the function type: a declaration of it, or with * a pointer to it, wherever the
 * pointer is kept. typeof of a pointer to a function keeps what the call has to know about the parameters. */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
static int medium = 300, large = 70000;

struct rec { long a, b, c; };
static int two(int a, int b) { return a * 10 + b; }
static double half(double a, float b) { return a / 2 + b; }
static float twice(float a) { return a * 2; }
static char *word(int n) { return n ? "yes" : "no"; }
static void say(const char *s) { puts(s); }
static unsigned char low(int v) { return (unsigned char)v; }
static struct rec make(int a, int b) { struct rec r = {a, b, a + b}; return r; }
static int take(struct rec r, _Bool b) { return (int)r.c + b; }
static long wide(signed char a, short b, long c, unsigned d) { return a + b + c + d; }
static int old(int, int);
static int old(int a, int b) { return a - b; }
static int sum(int n, ...) {
    va_list ap;
    int s = 0;
    va_start(ap, n);
    while (n--) s = s * 10 + va_arg(ap, int);
    va_end(ap);
    return s;
}

static __typeof__(two) later;
static int use(void) { return later(1, 1); }
static int later(int a, int b) { return a + b * 100; }

struct ops { int n; __typeof__(two) *f; __typeof__(&two) g; __typeof__(half) *h; };
static struct ops g_ops = {1, two, two, half};
static __typeof__(two) *g_one = two;
static __typeof__(half) *g_row[2] = {half, half};
typedef __typeof__(two) two_fn;
typedef __typeof__(two) *two_ptr;
typedef __typeof__(half) *half_ptr;

static int call(__typeof__(two) *f, __typeof__(two) g) { return (*f)(1, 2) + g(3, 4) + (*g)(5, 6); }
static double call_half(__typeof__(half) *f) { return f(3, 1) + (*f)(5, 1); }
static __typeof__(two) *pick(void) { return two; }

int main(void) {
    __typeof__(two) *t = two;
    __typeof__(two) *second = &two;
    two_ptr *pp = &t;
    __typeof__(two) *row[2] = {two, two};
    printf("%d %d %d %d\n", t(1, 2), (*t)(3, 4), (**t)(5, 6), (*second)(7, 8));
    printf("%d %d %d %d\n", (*pp)(1, 2), (**pp)(3, 4), row[1](5, 6), (*row[0])(7, 8));

    struct ops v = {1, two, two, half}, *q = &v;
    printf("%d %d %d %d %g %g\n", v.f(1, 2), (*v.f)(3, 4), (*q->f)(5, 6), (*q->g)(7, 8), v.h(3, 1), (*q->h)(5, 1));
    printf("%d %d %g %g\n", (*g_one)(1, 2), (*g_ops.f)(3, 4), g_ops.h(3, 1), (*g_row[1])(5, 1));
    printf("%d %g %d\n", call(two, two), call_half(half), (*pick())(1, 9));

    __typeof__(*t) *a = t;
    __typeof__(t) b = t;
    __typeof__((two)) *c = b;
    __typeof__(&two) d = &two;
    two_fn *e = two;
    half_ptr f = half;
    printf("%d %d %d %d %d %g\n", (*a)(1, 2), (*b)(3, 4), (*c)(5, 6), (*d)(7, 8), (*e)(9, 1), (*f)(3, 1));

    __typeof__(half) *h = half;
    __typeof__(h) h2 = h;
    __typeof__(*h) *h3 = h;
    __typeof__(twice) *s = twice;
    printf("%g %g %g %g %g %g\n", h(3, 1), (*h)(5, 1), h2(7, 1), (*h3)(9, 1), s(3), (*s)(4));

    __typeof__(sum) *m = sum;
    __typeof__(old) *o = old;
    __typeof__(low) *l = low;
    __typeof__(wide) *w = wide;
    printf("%d %d %d %d %ld\n", (*m)(3, 1, 2, 3), m(2, 4, 5), (*o)(9, 4), (*l)(medium), (*w)(medium, large, 5, 7));

    __typeof__(word) *y = word;
    __typeof__(say) *z = say;
    __typeof__(make) *k = make;
    __typeof__(take) *n = take;
    __typeof__(strlen) *len = strlen;
    struct rec r = (*k)(3, 4);
    (*z)("say");
    printf("%s %s %ld %d %d\n", y(1), y(0), r.c, (*n)(r, 5), (int)(*len)("four"));

    void *raw = (void *)two;
    printf("%d %d %d\n", (*(__typeof__(two) *)raw)(1, 2), ((__typeof__(two) *)raw)(3, 4), use());
    printf("%d %d %d\n", (int)sizeof(__typeof__(two)), sizeof(__typeof__(two) *) == sizeof(void *), t == two);
    return 0;
}
