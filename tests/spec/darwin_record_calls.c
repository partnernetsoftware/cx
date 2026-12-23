/* Records by value between the program and libSystem, and through pointers and variadic calls of its own, for the
 * default backend on osx/arm64.  tools/check-win-host-calls.cx builds this and looks for the register moves; the
 * macos-arm64 job runs it.  The default backend passed the address of every record, so conj changed nothing, cabs
 * gave a wrong number and lldiv crashed. */
/* Also narrow arguments on the stack in calls through pointers. */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

typedef struct { double v[2]; } Dc;
typedef struct { float v[2]; } Fc;
typedef struct { long long quot, rem; } Ll;
typedef struct { unsigned char b[5]; } Five;
typedef struct { double v[3]; } Three;
typedef struct { float v[3]; } Color;
typedef struct { long long v[3]; } Big;

#pragma cx import "libSystem" cabs
#pragma cx import "libSystem" conj
#pragma cx import "libSystem" conjf
#pragma cx import "libSystem" lldiv
extern double cabs(Dc);
extern Dc conj(Dc);
extern Fc conjf(Fc);
extern Ll lldiv(long long, long long);

static int bad;
static void is(const char *what, double got, double want) {
    if (got == want) return;
    printf("DARWIN_RECORD_CALLS FAIL %s got %g want %g\n", what, got, want);
    bad++;
}

/* An int, eight doubles in all (the last record goes to the stack), then small and large records. */
static Three mix(int k, Three a, Three b, Three c, Five d, Big e) {
    Three r = {{k + a.v[0] + b.v[1] * 10 + c.v[2] * 100, d.b[0] + d.b[4], (double)(e.v[0] + e.v[2])}};
    e.v[0] = 0;
    return r;
}
/* The third and fourth records are on the stack, packed. */
static double colors(Color a, Color b, Color c, Color d) {
    return a.v[2] + b.v[0] * 10 + c.v[0] * 100 + c.v[2] * 1000 + d.v[0] * 10000 + d.v[2] * 100000;
}
/* The named record is in v registers; every unnamed argument is on the stack. */
static double sum(Fc first, int n, ...) {
    va_list ap;
    double s = first.v[0] + first.v[1];
    va_start(ap, n);
    while (n--) {
        Dc d = va_arg(ap, Dc);
        Five f = va_arg(ap, Five);
        Color c = va_arg(ap, Color);
        Big b = va_arg(ap, Big);
        s += d.v[0] + d.v[1] * 10 + f.b[4] * 100 + c.v[2] * 4 + (double)b.v[2] * 1000 + va_arg(ap, double);
    }
    va_end(ap);
    return s;
}
/* Called through pointers only: the last four are on the stack, each at its own size. */
static int narrow(int a, int b, int c, int d, int e, int f, int g, int h, int i, char j, short k, int l) {
    return a + b + c + d + e + f + g + h + i * 1000 + j * 100 + k * 10 + l;
}
typedef int (*Narrow)(int, int, int, int, int, int, int, int, int, char, short, int);
static int (*global_narrow)(int, int, int, int, int, int, int, int, int, char, short, int) = narrow;
static int parameter(int (*q)(int, int, int, int, int, int, int, int, int, char, short, int)) {
    return q(0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4);
}
/* Eight arguments, the last three on the stack. */
static double member_narrow(Dc a, Ll b, Ll c, Ll d, Ll e, char f, short g, int h) {
    return a.v[0] + b.rem + c.rem + d.rem + e.rem + f * 100 + g * 1000 + h * 10000;
}
struct Ops { double (*call)(Dc, Ll, Ll, Ll, Ll, char, short, int); };

int main(void) {
    Dc d = {{3, 4}};
    Fc f = {{3.5f, 4.5f}};
    is("cabs", cabs(d), 5);
    d = conj(d);
    is("conj re", d.v[0], 3);
    is("conj im", d.v[1], -4);
    f = conjf(f);
    is("conjf re", f.v[0], 3.5);
    is("conjf im", f.v[1], -4.5);
    Ll q = lldiv(1000000000007LL, 10);
    is("lldiv quot", (double)q.quot, 100000000000.0);
    is("lldiv rem", (double)q.rem, 7);

    Three a = {{1, 2, 3}}, b = {{4, 5, 6}}, c = {{7, 8, 9}};
    Five five = {{10, 0, 0, 0, 20}};
    Color e = {{1, 2, 3}}, g = {{4, 5, 6}};
    Big big = {{100, 200, 300}};
    Three (*p)(int, Three, Three, Three, Five, Big) = mix;
    double (*pc)(Color, Color, Color, Color) = colors;
    for (int i = 0; i < 2; i++) {
        Three r = i ? p(2, a, b, c, five, big) : mix(2, a, b, c, five, big);
        is("mix 0", r.v[0], 953);
        is("mix 1", r.v[1], 30);
        is("mix 2", r.v[2], 400);
        is("colors", i ? pc(e, g, e, g) : colors(e, g, e, g), 3 + 40 + 100 + 3000 + 40000 + 600000);
    }
    is("argument unchanged", (double)big.v[0], 100);
    is("variadic", sum(f, 2, d, five, e, big, 0.25, d, five, e, big, 0.5), -1 + 2 * (3 - 40 + 2000 + 12 + 300000) + 0.75);
    int (*local)(int, int, int, int, int, int, int, int, int, char, short, int) = narrow;
    Narrow named = narrow;
    struct Ops ops = {member_narrow};
    is("stack arguments, global pointer", global_narrow(0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4), 1234);
    is("stack arguments, local pointer", local(0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4), 1234);
    is("stack arguments, typedef", named(0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4), 1234);
    is("stack arguments, parameter", parameter(narrow), 1234);
    q.rem = 1;
    is("stack arguments, member", ops.call(d, q, q, q, q, 5, 6, 7), 3 + 4 + 500 + 6000 + 70000);
    printf("DARWIN_RECORD_CALLS %s\n", bad ? "FAIL" : "PASS");
    return bad != 0;
}
