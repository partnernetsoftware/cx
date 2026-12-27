/* A file-scope pointer with external linkage, initialized with a static function: it holds the address every other
   use of the function has, and a call through it passes every argument.  The exit status counts the wrong results
   (tools/win-fnptr-plain-gate.cx runs this program on Windows). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int (*Four)(int, int, int, int);
typedef int Function(int, int, int, int);
typedef Function *Star;
typedef double (*Mixed)(double, int, double, int, double);
typedef float (*Single)(int, float, float, float, float);
typedef struct { int a, b, c, d, e; } Big;
typedef struct { short a; char b; } Small;
typedef Big (*BigCall)(int, Big, int);
typedef Small (*SmallCall)(Small, int, int, int);
typedef unsigned long long (*Wide)(int, int, unsigned long long, int);
typedef char *(*Text)(char *, int, int, const char *);
typedef void (*Store)(int, int, int);
typedef int (*Compare)(const void *, const void *);
typedef int (*N1)(int);
typedef int (*N2)(int, int);
typedef int (*N3)(int, int, int);
typedef int (*N5)(int, int, int, int, int);
typedef int (*N6)(int, int, int, int, int, int);
typedef int (*N7)(int, int, int, int, int, int, int);
typedef int (*N8)(int, int, int, int, int, int, int, int);

static int stored;
static int f(int a, int b, int c, int d) { return a * 1000 + b * 100 + c * 10 + d; }
static int h(int a, int b, int c, int d) { return a + b * 10 + c * 100 + d * 1000; }
static int later(int, int, int, int);
int open_f(int a, int b, int c, int d) { return f(d, c, b, a) + 1; }
static double mixed(double a, int b, double c, int d, double e) { return a + b * 10 + c * 100 + d * 1000 + e * 10000; }
static float single(int a, float b, float c, float d, float e) { return a + b * 10 + c * 100 + d * 1000 + e * 10000; }
static Big big(int k, Big s, int m) { s.a += k; s.e += m; return s; }
static Small small(Small s, int a, int b, int c) { s.a = (short)(s.a + a * 100 + b * 10 + c); return s; }
static unsigned long long wide(int a, int b, unsigned long long c, int d) { return c + a + b + d; }
static char *text(char *a, int b, int c, const char *d) { a[0] = (char)(b + c); a[1] = d[0]; a[2] = 0; return a; }
static void store(int a, int b, int c) { stored = a * 100 + b * 10 + c; }
static int less(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
static int n1(int a) { return a; }
static int n2(int a, int b) { return a * 10 + b; }
static int n3(int a, int b, int c) { return n2(a, b) * 10 + c; }
static int n5(int a, int b, int c, int d, int e) { return f(a, b, c, d) * 10 + e; }
static int n6(int a, int b, int c, int d, int e, int g) { return n5(a, b, c, d, e) * 10 + g; }
static int n7(int a, int b, int c, int d, int e, int g, int i) { return n6(a, b, c, d, e, g) * 10 + i; }
static int n8(int a, int b, int c, int d, int e, int g, int i, int j) { return n7(a, b, c, d, e, g, i) * 10 + j; }

Four plain = f, second = h;
Four address = &f;
Star star = f, star_address = &h;
int (*inlined)(int, int, int, int) = f;
Four early = later;
Four open_pointer = open_f;
static Four hidden = f;
Mixed mixed_pointer = mixed;
Single single_pointer = single;
BigCall big_pointer = big;
SmallCall small_pointer = small;
Wide wide_pointer = wide;
Text text_pointer = text;
Store store_pointer = store;
Compare compare = less;
N1 p1 = n1;
N2 p2 = n2;
N3 p3 = n3;
N5 p5 = n5;
N6 p6 = n6;
N7 p7 = n7;
N8 p8 = n8;
Four table[2] = { f, h };
struct inner { int n; Four call; };
struct outer { int n; struct inner in; Four calls[2]; };
struct outer nested = { 1, { 2, f }, { h, f } };
struct inner designated = { .call = h, .n = 3 };

static int through(Four p) { return p(5, 6, 7, 8); }

static int wrong;
static void expect(const char *name, long long got, long long want) {
    if (got != want) wrong++;
    printf("%s %lld\n", name, got);
}

int main(void) {
    int v[5] = { 5, 3, 4, 1, 2 };
    char b[4];
    Four local = f;
    Big s = { 1, 2, 3, 4, 5 }, r;
    Small q = { 7, 65 };
    expect("plain", plain(1, 2, 3, 4), 1234);
    expect("second", second(1, 2, 3, 4), 4321);
    expect("address", address(1, 2, 3, 4), 1234);
    expect("star", star(1, 2, 3, 4), 1234);
    expect("star-address", star_address(1, 2, 3, 4), 4321);
    expect("equal-star", star == plain, 1);
    expect("inlined", inlined(1, 2, 3, 4), 1234);
    expect("early", early(1, 2, 3, 4), 23);
    expect("open", open_pointer(1, 2, 3, 4), 4322);
    expect("hidden", hidden(1, 2, 3, 4), 1234);
    expect("through", through(plain), 5678);
    expect("equal-function", plain == f, 1);
    expect("equal-address", plain == address, 1);
    expect("equal-static", plain == hidden, 1);
    expect("equal-local", plain == local, 1);
    expect("equal-element", plain == table[0], 1);
    expect("mixed", (long long)mixed_pointer(1, 2, 3, 4, 5), 54321);
    expect("single", (long long)single_pointer(1, 2, 3, 4, 5), 54321);
    r = big_pointer(10, s, 20);
    expect("big", r.a * 10000 + r.b * 1000 + r.c * 100 + r.d * 10 + r.e, 112365);
    q = small_pointer(q, 1, 2, 3);
    expect("small", q.a * 100 + q.b, 13065);
    expect("wide", (long long)wide_pointer(1, 2, 1234567890123ULL, 4), 1234567890130LL);
    expect("text", strcmp(text_pointer(b, 60, 5, "z"), "Az"), 0);
    store_pointer(1, 2, 3);
    expect("store", stored, 123);
    qsort(v, 5, sizeof v[0], compare);
    expect("sorted", f(v[0], v[1], v[2], v[3]) * 10 + v[4], 12345);
    expect("p1", p1(1), 1);
    expect("p2", p2(1, 2), 12);
    expect("p3", p3(1, 2, 3), 123);
    expect("p5", p5(1, 2, 3, 4, 5), 12345);
    expect("p6", p6(1, 2, 3, 4, 5, 6), 123456);
    expect("p7", p7(1, 2, 3, 4, 5, 6, 7), 1234567);
    expect("p8", p8(1, 2, 3, 4, 5, 6, 7, 8), 12345678);
    expect("table", table[0](1, 2, 3, 4) + table[1](1, 2, 3, 4), 5555);
    expect("nested", nested.in.call(1, 2, 3, 4), 1234);
    expect("nested-array", nested.calls[0](1, 2, 3, 4), 4321);
    expect("designated", designated.call(1, 2, 3, 4), 4321);
    plain = h;
    expect("assigned", plain(1, 2, 3, 4), 4321);
    return wrong;
}

static int later(int a, int b, int c, int d) { return a * b * c * d - a; }
