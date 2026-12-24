/* GNU statement expressions: the value has every scalar, pointer and record type and an rvalue conversion. */
#include <stdio.h>
#include <string.h>

struct s1 { signed char a; };
struct s3 { unsigned char a[3]; };
struct s8 { int a, b; };
struct s12 { int a, b, c; };
struct s24 { double d; long long l; float f; };
struct big { long long v[700]; };
union un { int i; float f; long long l; };
struct bits { unsigned a : 3; signed b : 5; unsigned long long c : 40; };

static int calls;
static int next(void) { return ++calls; }
static struct big g_big;
static signed char g_sc = -7;
static unsigned short g_us = 65535;

#define SAME(type, init) do { \
    type want = (init); \
    type got = ({ type t = want; t; }); \
    printf("%s %d %d %d\n", #type, memcmp(&want, &got, sizeof(type) > 8 ? 8 : sizeof(type)) == 0, \
           (int)(sizeof(({ type t = want; t; })) == sizeof(type)), ({ type t = want; t; }) == want); \
} while (0)

#define MAX(a, b) ({ __typeof__(a) a_ = (a); __typeof__(b) b_ = (b); a_ > b_ ? a_ : b_; })

static struct s12 make(int n) { struct s12 r = {n, n + 1, n + 2}; return r; }
static int sum12(struct s12 s) { return s.a * 100 + s.b * 10 + s.c; }
static int twice(int x) { return 2 * x; }

static struct s24 ret_record(int n) {
    return ({ struct s24 t = {n + 0.5, n, 0.25f}; t.l *= 3; t; });
}
static void nothing(int *p) { return ({ ++*p; (void)0; }); }

int main(void) {
    SAME(char, 'x');
    SAME(signed char, -5);
    SAME(unsigned char, 250);
    SAME(short, -1234);
    SAME(unsigned short, 65000);
    SAME(int, -123456);
    SAME(unsigned int, 4000000000u);
    SAME(long long, -5000000000LL);
    SAME(unsigned long long, 18446744073709551615ULL);
    SAME(float, 1.25f);
    SAME(double, -2.5);
    SAME(_Bool, 1);
    SAME(char *, (char *)&calls);

    long double ld = ({ long double t = 3.5L; t * 2; }) + ({ long double u = 0.25L; u; });
    printf("ld %d\n", ld == 7.25L);

    /* conversion and promotion of the value in the enclosing expression */
    printf("%d %d %d\n", ({ g_sc; }) - 1, ({ g_us; }) + 1, ({ signed char c = -1; c; }) < 0);
    printf("%d\n", ({ unsigned int u = 1; u; }) - 2 > 0);
    double mix = ({ int i = 3; i; }) / 2.0;
    printf("%.2f %.2f\n", mix, 1 + ({ 0.5f; }));

    /* records: member, copy, argument, return, conditional */
    struct s1 a1 = ({ struct s1 t = {-3}; t; });
    struct s3 a3 = ({ struct s3 t = {{1, 2, 3}}; t.a[1] = 9; t; });
    struct s8 a8 = ({ make(3); struct s8 t = {4, 5}; t; });
    struct s12 a12 = ({ struct s12 t = make(next()); t.b += 40; t; });
    printf("%d %d %d %d %d %d\n", a1.a, a3.a[0], a3.a[1], a3.a[2], a8.a, a8.b);
    printf("%d %d %d\n", a12.a, a12.b, a12.c);
    printf("%d\n", sum12(({ struct s12 t = {1, 2, 3}; t; })) + sum12(({ make(4); })));
    printf("%d\n", ({ struct s12 t = {7, 8, 9}; t; }).c + ({ a12; }).a);
    struct s24 r = ret_record(6);
    printf("%.2f %lld %.2f\n", r.d, r.l, r.f);
    a12 = calls ? ({ make(20); }) : ({ struct s12 t = {0, 0, 0}; t; });
    printf("%d\n", sum12(a12));
    for (int i = 0; i < 700; i++) g_big.v[i] = i * 3;
    struct big b = ({ struct big t = g_big; t.v[699] += 1; t; });
    printf("%lld %lld %lld\n", b.v[1], b.v[698], b.v[699]);
    printf("%lld\n", ({ struct big t = b; t.v[5] = 77; t; }).v[5] + ({ b; }).v[5]);
    union un u = ({ union un t; t.l = 0; t.f = 1.0f; t; });
    printf("%x\n", (unsigned)u.i);
    struct bits bf = {5, -9, 0xabcdef1234ULL};
    printf("%d %d %llx\n", ({ bf.a; }), ({ bf.b; }), (unsigned long long)({ bf.c; }));
    /* a value is a copy: the source may change before it is used */
    struct s8 src = {1, 2};
    struct s8 old = ({ struct s8 t = src; src.a = 50; t; });
    printf("%d %d\n", old.a, src.a);
    /* a record type of the block itself */
    printf("%d\n", ({ struct in { int p, q; } t = {30, 12}; t; }).p + ({ struct in { char p; int z[2]; } t = {5, {6, 7}}; t; }).z[1]);

    /* pointers, arrays that decay, functions */
    static int table[4] = {10, 20, 30, 40};
    printf("%d %d\n", ({ table; })[2], *({ &table[3]; }));
    printf("%d\n", (int)sizeof(({ table; })) == (int)sizeof(int *));
    printf("%d %d\n", ({ twice; })(21), ({ int (*fp)(int) = twice; fp; })(4));
    printf("%s\n", ({ const char *s = "text"; s + 1; }));

    /* void */
    int k = 0;
    ({ k = 5; });
    (void)({ k++; });
    ({ if (k) k += 10; });
    ({ int unused = k; (void)unused; });
    ({ });
    nothing(&k);
    printf("%d\n", k);
    k ? ({ k = 1; (void)0; }) : (void)0;
    printf("%d %d %d\n", k, ({ 3;; }), ({ goto l; k = 99; l: k + 5; }));

    /* unevaluated operands leave no trace */
    printf("%d %d\n", (int)sizeof(({ next(); 1LL; })), calls);
    __typeof__(({ static int hidden = 3; hidden += next(); short s = 4; s; })) sh = 70;
    printf("%d %d %d\n", (int)sizeof sh, sh, calls);
    printf("%d\n", _Generic(({ 1.0f; }), float: 1, double: 2, default: 3));
    k = MAX(next(), 2);
    printf("%d %d\n", k, calls);
    printf("%d %.1f\n", MAX(MAX(3, 9), MAX(MAX(4, 1), 5)), MAX(1.5, 2));
    return 0;
}
