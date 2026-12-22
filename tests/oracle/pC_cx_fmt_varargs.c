/* cx_fmt takes what printf takes: floating arguments, and up to 21 after the format, in any mix.  It returns 0 when the
 * whole text fits, else 1, and then the default back ends leave an empty destination. */
#include <stdio.h>
#include <string.h>
#ifndef __UNISA__
#include <stdarg.h>
static int cx_fmt(char *dst, size_t cap, const char *fmt, ...) {
    va_list ap;
    int n;
    if (!dst || !cap) return 1;
    va_start(ap, fmt);
    n = vsnprintf(dst, cap, fmt, ap);
    va_end(ap);
    if (n < 0 || (size_t)n >= cap) { dst[0] = 0; return 1; }
    return 0;
}
#endif

static char text[512];
static double half(int a) { return a / 2.0; }
static void show(int rc) { printf("%d [%s]\n", rc, text); }

#ifndef __CX_LINUX_TAPE__ /* Tape names no function cx_fmt, keeps the cut text and does not test the destination */
static int bad;
static void check(int line, int rc, int want_rc, const char *want) {
    if (rc == want_rc && !strcmp(text, want)) return;
    printf("line %d: %d [%s], not %d [%s]\n", line, rc, text, want_rc, want);
    bad++;
}
typedef int (*Format)(char *, size_t, const char *, ...);
struct Entry { int k; Format f; };
static Format one = cx_fmt;
static const Format table[2] = {cx_fmt, cx_fmt};
static struct Entry entry = {3, cx_fmt};
static struct { const char *name; Format f; } named[] = {{"first", cx_fmt}, {"second", cx_fmt}};
static void addresses(void) {
    static Format inner = cx_fmt;
    static struct Entry last = {.f = &cx_fmt, .k = 5};
    Format p = cx_fmt, q = &cx_fmt;
    check(__LINE__, one(text, sizeof text, "%d %g", 1, 0.5), 0, "1 0.5");
    check(__LINE__, table[1](text, sizeof text, "%g %s", 1.5, "table"), 0, "1.5 table");
    check(__LINE__, entry.f(text, sizeof text, "%d %g", entry.k, 2.5), 0, "3 2.5");
    check(__LINE__, named[1].f(text, sizeof text, "%s %g", named[1].name, 3.25), 0, "second 3.25");
    check(__LINE__, inner(text, sizeof text, "%g", 3.5), 0, "3.5");
    check(__LINE__, last.f(text, sizeof text, "%d %g", last.k, 4.5), 0, "5 4.5");
    check(__LINE__, p(text, sizeof text, "%d %g %s", 7, 5.5, "x"), 0, "7 5.5 x");
    check(__LINE__, (*q)(text, sizeof text, "%g %d", 6.5, p == q), 0, "6.5 1");
    check(__LINE__, p(text, 4, "%g", 123.25), 1, "");
}
#endif

int main(void) {
    double d = -3.25;
    float f = 0.5f;
    long long big = -9000000000LL;
    unsigned u = 4000000000u;
    unsigned char c = 200;
    short h = -5;
    show(cx_fmt(text, sizeof text, "%.15g", 1.5));
    show(cx_fmt(text, sizeof text, "%d %.2f %s %.1f", 7, d, "x", (double)f));
    show(cx_fmt(text, sizeof text, "%g %g %g", f, half(5), 1e300));
    show(cx_fmt(text, sizeof text, "%d %d %d %u %lld %c %%", c, h, -1, u, big, 65));
    /* nine and more of each kind: past the argument registers of every ABI */
    show(cx_fmt(text, sizeof text, "%d %d %d %d %d %d %d %d %d %d %d %d %d", 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13));
    show(cx_fmt(text, sizeof text, "%g %g %g %g %g %g %g %g %g %g", .5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, 7.5, 8.5, 9.5));
    show(cx_fmt(text, sizeof text, "%d %g %d %g %d %g %d %g %d %g %d %g %d %g %d %g %d %g %s %lld %g", 1, .5, 2, 1.5, 3, 2.5,
                4, 3.5, 5, 4.5, 6, 5.5, 7, 6.5, 8, 7.5, 9, 8.5, "end", big, d));
    show(cx_fmt(text, sizeof text, "%s %g %s %g %s %g %s %g %s %g %s %g %s %g %s %g %s %g %d", "a", .5, "b", 1.5, "c", 2.5,
                "d", 3.5, "e", 4.5, "f", 5.5, "g", 6.5, "h", 7.5, "i", 8.5, 10));
    /* the text and its terminator fit exactly, then not */
    show(cx_fmt(text, 6, "%.3f", 1.125));
    printf("%d\n", cx_fmt(text, 5, "%.3f", 1.125));
    show(cx_fmt(text, 1, "%s", ""));
#ifndef __CX_LINUX_TAPE__
    addresses();
    check(__LINE__, cx_fmt(text, 5, "%.3f", 1.125), 1, "");
    check(__LINE__, cx_fmt(0, 8, "x"), 1, "");
    check(__LINE__, cx_fmt(text, 0, "x"), 1, "");
    if (bad) return 1;
#endif
    puts("cx_fmt end");
    return 0;
}
