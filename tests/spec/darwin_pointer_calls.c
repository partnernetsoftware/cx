/* Calls between the program and a library whose functions it gets from dlsym, in both directions, for osx/arm64.
 * Built twice by the macos-arm64 job: with -DHOST_LIBRARY by Apple clang as the library, and by CX as the program
 * (argument: the library's path).  Tape programs passed doubles in x registers, read results from x19 and gave the
 * library raw Tape addresses, so calls returned garbage and callbacks crashed. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct { double v[2]; } Dc;
typedef struct { float v[3]; } Color;
typedef struct { unsigned char b[5]; } Five;
typedef struct { long long v[3]; } Big;
typedef union { float f[2]; float x; } Overlap;

typedef double (*Unary)(double);
typedef int (*Narrow)(int, int, int, int, int, int, int, int, signed char, short, int, unsigned char, long);
typedef double (*Floats)(double, double, double, double, double, double, double, double, float, float, double, Color);
typedef Big (*Records)(Dc, Color, Five, Big, Overlap);
typedef double (*Vary)(const char *, int, ...);

#ifdef HOST_LIBRARY
/* Overwrite the registers a function must keep for its caller, call F as a caller may, and restore them. */
double call_unary(Unary f, double x) {
    register double r;
    __asm__ volatile("mov x19, #1\nmov x26, #2\nmov x28, #0\nfmov d8, xzr\n" ::: "x19", "x26", "x28", "d8");
    r = f(x);
    __asm__ volatile("" ::: "x19", "x20", "x21", "x22", "x23", "x24", "x25", "x26", "x27", "x28", "d8", "d9");
    return r;
}
double twice(double x) { return x * 2; }
long two_longs(long a, long b) { return a * 10 + b; }
double mixed(int a, double b, int c, float d) { return a + b * 10 + c * 100 + d * 1000; }
/* The upper half of an int register and the bytes above a stack argument hold anything. */
long call_long(long (*f)(int, long)) { return ((long (*)(long, long))f)(0x77000000fffffffbL, 9); }
int narrow(int a, int b, int c, int d, int e, int f, int g, int h, signed char i, short j, int k, unsigned char l, long m) {
    return a + b + c + d + e + f + g + h + i * 1000 + j * 100 + k * 10 + l + (int)m;
}
int call_narrow(Narrow f) { return f(1, 2, 3, 4, 5, 6, 7, 8, -9, -10, -11, 200, 5000000); }
int small(signed char a, unsigned char b, short c, unsigned short d) { return a * 1000000 + b * 1000 + c * 10 + d; }
double floats(double a, double b, double c, double d, double e, double f, double g, double h, float i, float j, double k, Color l) {
    return a + b + c + d + e + f + g + h + i * 10 + j * 100 + k * 1000 + l.v[0] * 10000 + l.v[2] * 100000;
}
double call_floats(Floats f) { Color c = {{1, 2, 3}}; return f(1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 4, c); }
Big records(Dc a, Color b, Five c, Big d, Overlap e) {
    Big r = {{(long long)(a.v[0] + a.v[1] * 10), (long long)(b.v[0] + b.v[2] * 10 + e.f[1] * 100), c.b[0] + c.b[4] + d.v[2]}};
    d.v[2] = 0;
    return r;
}
Big call_records(Records f) {
    Dc a = {{1, 2}}; Color b = {{3, 4, 5}}; Five c = {{6, 0, 0, 0, 7}}; Big d = {{0, 0, 800}}; Overlap e = {{0, 9}};
    return f(a, b, c, d, e);
}
double vary(const char *how, int n, ...) {
    va_list ap;
    double s = n;
    va_start(ap, n);
    for (; *how; how++) s = s * 10 + (*how == 'd' ? va_arg(ap, double) : *how == 'i' ? va_arg(ap, int) : (double)va_arg(ap, long));
    va_end(ap);
    return s;
}
#else
#pragma cx import "libSystem" dlopen
#pragma cx import "libSystem" dlsym
extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);

static int bad, seen;
static void *library;
static void is(const char *what, double got, double want) {
    if (got == want) return;
    printf("DARWIN_POINTER_CALLS FAIL %s got %g want %g\n", what, got, want);
    bad++;
}
static void *get(const char *name) {
    void *p = dlsym(library, name);
    if (p) return p;
    printf("DARWIN_POINTER_CALLS FAIL no %s\n", name);
    fflush(stdout);
    _exit(1);
    return 0;
}
/* A callback that itself calls an import, the library and the program. */
static double four(double x) {
    char text[32];
    snprintf(text, sizeof text, "%g", ((Unary)get("twice"))(x));
    seen += (int)strlen(text);
    return x * 4;
}
static long sum(int a, long b) { return a * 10L + b; }
static int my_narrow(int a, int b, int c, int d, int e, int f, int g, int h, signed char i, short j, int k, unsigned char l, long m) {
    return a + b + c + d + e + f + g + h + i * 1000 + j * 100 + k * 10 + l + (int)m;
}
static double my_floats(double a, double b, double c, double d, double e, double f, double g, double h, float i, float j, double k, Color l) {
    return a + b + c + d + e + f + g + h + i * 10 + j * 100 + k * 1000 + l.v[0] * 10000 + l.v[2] * 100000;
}
static Big my_records(Dc a, Color b, Five c, Big d, Overlap e) {
    Big r = {{(long long)(a.v[0] + a.v[1] * 10), (long long)(b.v[0] + b.v[2] * 10 + e.f[1] * 100), c.b[0] + c.b[4] + d.v[2]}};
    d.v[2] = 0;
    return r;
}
static double my_vary(const char *how, int n, ...) {
    va_list ap;
    double s = n;
    va_start(ap, n);
    for (; *how; how++) s = s * 10 + (*how == 'd' ? va_arg(ap, double) : *how == 'i' ? va_arg(ap, int) : (double)va_arg(ap, long));
    va_end(ap);
    return s;
}
static double through(Vary f) { return f("dil", 1, 2.0, 3, 4L); }
static int unprototyped(int a, int b, int c, int d, int e, int f, int g, int h, int i, long j, int k) {
    return a + b + c + d + e + f + g + h + i * 10 + (int)j * 100 + k * 1000;
}
static int down(const void *a, const void *b) { return *(const int *)b - *(const int *)a; }

int main(int argc, char **argv) {
    if (argc < 2 || !(library = dlopen(argv[1], 2))) { puts("DARWIN_POINTER_CALLS FAIL no library"); return 1; }
    Dc a = {{1, 2}}; Color b = {{3, 4, 5}}; Five c = {{6, 0, 0, 0, 7}}; Big d = {{0, 0, 800}}; Overlap e = {{0, 9}};
    Color color = {{1, 2, 3}};
    int wide_a = 0x101, wide_b = 0x203, wide_c = 0x1fffe, wide_d = 0x30004;

    is("double", ((Unary)get("twice"))(1.5), 3);
    is("longs", (double)((long (*)(long, long))get("two_longs"))(3, 4), 34);
    is("mixed", ((double (*)(int, double, int, float))get("mixed"))(1, 2.0, 3, 4.0f), 4321);
    is("small", ((int (*)(signed char, unsigned char, short, unsigned short))get("small"))(wide_a, wide_b, wide_c, wide_d), 1000000 + 3000 - 20 + 4);
    is("vary", ((Vary)get("vary"))("dil", 1, 2.0, 3, 4L), 1234);
    is("callback double", ((double (*)(Unary, double))get("call_unary"))(four, 1.25), 5);
    is("callback ran", seen, 3);
    is("callback int, long", (double)((long (*)(long (*)(int, long)))get("call_long"))(sum), -41);
    is("callback narrow", ((int (*)(Narrow))get("call_narrow"))(my_narrow), 36 - 9000 - 1000 - 110 + 200 + 5000000);
    is("callback floats", ((double (*)(Floats))get("call_floats"))(my_floats), 8 + 20 + 300 + 4000 + 10000 + 300000);
    Narrow narrow[2] = {my_narrow, (Narrow)get("narrow")};
    Floats floats[2] = {my_floats, (Floats)get("floats")};
    Records records[2] = {my_records, (Records)get("records")};
    for (int i = 0; i < 3; i++) {
        if (i < 2) is("narrow", narrow[i](1, 2, 3, 4, 5, 6, 7, 8, -9, -10, -11, 200, 5000000), 36 - 9000 - 1000 - 110 + 200 + 5000000);
        if (i < 2) is("floats", floats[i](1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 4, color), 8 + 20 + 300 + 4000 + 10000 + 300000);
        Big r = i < 2 ? records[i](a, b, c, d, e) : ((Big (*)(Records))get("call_records"))(my_records);
        is("records 0", (double)r.v[0], 21);
        is("records 1", (double)r.v[1], 953);
        is("records 2", (double)r.v[2], 813);
    }
    is("argument unchanged", (double)d.v[2], 800);
    is("own variadic", through(my_vary), 1234);
    int (*old)() = unprototyped;
    is("no prototype", old(1, 1, 1, 1, 1, 1, 1, 1, 2, 3L, 4), 8 + 20 + 300 + 4000);
    int order[4] = {3, 9, 1, 5};
    qsort(order, 4, sizeof order[0], down);
    is("qsort", order[0] * 1000 + order[1] * 100 + order[2] * 10 + order[3], 9531);
    printf("DARWIN_POINTER_CALLS %s\n", bad ? "FAIL" : "PASS");
    return bad != 0;
}
#endif
