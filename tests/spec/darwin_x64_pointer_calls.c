/* Calls through dlsym pointers and library callbacks on osx/x86_64.  Built with -DHOST_LIBRARY by the system
 * compiler this is the library; built by CX it is the program, which takes the library's path.  The default backend
 * passed a float as a double and gave the library callbacks that read their floating arguments from integer
 * registers.  It also left the upper half of the int that an imported function returns as it was.
 * tools/check-win-host-calls.cx builds the program and looks for the conversions; the macos-x86_64 job runs it on both
 * backends. */
#include <stdarg.h>
typedef struct { float a, b; } F2;
typedef struct { double a; long b; } Dl;
typedef struct { double v[4]; } Big;
typedef double (*Mix)(int, double, int, float);
typedef double (*Dd)(double);
typedef double (*Many)(float, double, float, double, float, double, float, double, float, int, int, int, int, int, int, int);
typedef double (*Rf)(F2, int, Dl, Big);
typedef F2 (*Mf)(float, float);
typedef Dl (*Ml)(double, long);
typedef Big (*Mb)(double);
typedef float (*Ff)(float);
typedef double (*Va)(int, ...);

#ifdef HOST_LIBRARY
double h_mix(int a, double b, int c, float d) { return a + b * 10 + c * 100 + d * 1000; }
double h_many(float a, double b, float c, double d, float e, double f, float g, double h, float i, int j, int k, int l,
              int m, int n, int o, int p) {
    return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g + 8 * h + 9 * i + 10 * j + 11 * k + 12 * l + 13 * m +
           14 * n + 15 * o + 16 * p;
}
double h_records(F2 a, int b, Dl c, Big d) { return a.a + 2 * a.b + 3 * b + 4 * c.a + 5 * c.b + 6 * d.v[0] + 7 * d.v[3]; }
F2 h_f2(float a, float b) { F2 r = {b, a}; return r; }
Dl h_dl(double a, long b) { Dl r = {b, (long)a}; return r; }
Big h_big(double a) { Big r = {{a, a + 1, a + 2, a + 3}}; return r; }
float h_ff(float a) { return a + 0.5f; }
double h_va(int n, ...) {
    va_list ap;
    double s = 0;
    va_start(ap, n);
    for (int i = 0; i < n; i++) s = s * 10 + (i & 1 ? va_arg(ap, double) : va_arg(ap, int));
    va_end(ap);
    return s;
}
double c_mix(Mix f) { return f(1, 2, 3, 4); }
double c_dd(Dd f) { return f(1.5) + 1; }
double c_many(Many f) { return f(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16); }
double c_records(Rf f) { F2 a = {1, 2}; Dl c = {4, 5}; Big d = {{6, 0, 0, 7}}; return f(a, 3, c, d); }
double c_results(Mf f, Ml g, Mb h, Ff k) {
    F2 a = f(1, 2);
    Dl b = g(3, 4);
    Big c = h(5);
    return a.a * 100000 + a.b * 10000 + b.a * 1000 + b.b * 100 + c.v[3] * 10 + k(1);
}
#else
#include <stdio.h>
#pragma cx import "libSystem" dlopen
#pragma cx import "libSystem" dlsym
#pragma cx import "libSystem" close
extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);
extern int close(int);

static int bad;
static void is(const char *what, double got, double want) {
    if (got == want) return;
    printf("DARWIN_X64_POINTER_CALLS FAIL %s got %g want %g\n", what, got, want);
    bad = 1;
}
static double mix(int a, double b, int c, float d) { return a + b * 10 + c * 100 + d * 1000; }
static double dd(double x) { return x * 4; }
static double many(float a, double b, float c, double d, float e, double f, float g, double h, float i, int j, int k,
                   int l, int m, int n, int o, int p) {
    return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g + 8 * h + 9 * i + 10 * j + 11 * k + 12 * l + 13 * m +
           14 * n + 15 * o + 16 * p;
}
static double records(F2 a, int b, Dl c, Big d) {
    return a.a + 2 * a.b + 3 * b + 4 * c.a + 5 * c.b + 6 * d.v[0] + 7 * d.v[3];
}
static F2 f2(float a, float b) { F2 r = {b, a}; return r; }
static Dl dl(double a, long b) { Dl r = {b, (long)a}; return r; }
static Big big(double a) { Big r = {{a, a + 1, a + 2, a + 3}}; return r; }
static float ff(float a) { return a + 0.5f; }
static double va(int n, ...) {
    va_list ap;
    double s = 0;
    va_start(ap, n);
    for (int i = 0; i < n; i++) s = s * 10 + (i & 1 ? va_arg(ap, double) : va_arg(ap, int));
    va_end(ap);
    return s;
}
static Dd global = dd;
static long long closed(void) { return close(-1) + 4660LL; }
struct Table { Mix mix; Va va; };

/* The pointers under test, once with the library's functions and once with the program's own. */
static void calls(const char *who, Mix m, Many n, Rf r, Mf f, Ml l, Mb b, Ff g, Va v) {
    F2 a = {1, 2};
    Dl c = {4, 5};
    Big d = {{6, 0, 0, 7}};
    struct Table t = {m, v};
    puts(who);
    is("mixed", m(1, 2, 3, 4), 4321);
    is("mixed field", t.mix(1, 2, 3, 4), 4321);
    is("many", n(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16), 1496);
    is("records", r(a, 3, c, d), 140);
    a = f(1, 2); is("two floats", a.a * 10 + a.b, 21);
    c = l(3, 4); is("double and long", c.a * 10 + c.b, 43);
    d = b(5); is("four doubles", d.v[0] * 10 + d.v[3], 58);
    is("float", g(1), 1.5);
    is("variadic", v(6, 1, 2.0, 3, 4.0, 5, 6.0), 123456);
    is("variadic field", t.va(6, 1, 2.0, 3, 4.0, 5, 6.0), 123456);
}

int main(int argc, char **argv) {
    void *h = argc == 2 ? dlopen(argv[1], 2) : 0;
    if (!h) { puts("DARWIN_X64_POINTER_CALLS REFUSE no library"); return 2; }
    calls("library", (Mix)dlsym(h, "h_mix"), (Many)dlsym(h, "h_many"), (Rf)dlsym(h, "h_records"), (Mf)dlsym(h, "h_f2"),
          (Ml)dlsym(h, "h_dl"), (Mb)dlsym(h, "h_big"), (Ff)dlsym(h, "h_ff"), (Va)dlsym(h, "h_va"));
    Va own = va; /* named in a call, Tape refuses it: a library could not call it */
    calls("program", mix, many, records, f2, dl, big, ff, own);
    double (*mc)(Mix) = (double (*)(Mix))dlsym(h, "c_mix");
    double (*dc)(Dd) = (double (*)(Dd))dlsym(h, "c_dd");
    double (*nc)(Many) = (double (*)(Many))dlsym(h, "c_many");
    double (*rc)(Rf) = (double (*)(Rf))dlsym(h, "c_records");
    double (*sc)(Mf, Ml, Mb, Ff) = (double (*)(Mf, Ml, Mb, Ff))dlsym(h, "c_results");
    is("callback mixed", mc(mix), 4321);
    is("callback double", dc(dd), 7);
    is("callback from a global", dc(global), 7);
    is("callback many", nc(many), 1496);
    is("callback records", rc(records), 140);
    is("callback results", sc(f2, dl, big, ff), 214381.5);
    is("same address", global == dd, 1);
    is("int of an import", (double)closed(), 4659);
    puts(bad ? "DARWIN_X64_POINTER_CALLS FAIL" : "DARWIN_X64_POINTER_CALLS PASS");
    return bad;
}
#endif
