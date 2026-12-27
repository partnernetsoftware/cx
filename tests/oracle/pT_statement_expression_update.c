/* The value of a GNU statement expression is that of its last statement, also
 * when that is an update whose value a plain statement discards. */
#ifdef __clang__
#pragma clang diagnostic ignored "-Wunused-value"
#endif
#include <stdio.h>

struct pair { int a; unsigned char b; };
static int global = 5;
static int id(int v) { return v; }
static int sum(int a, unsigned b, long long c) { return a + (int)b + (int)c; }

int main(void) {
    int i = 3, step = 4, a;
    unsigned u = 4000000000u;
    long long w = 5000000000LL;
    unsigned long long uw = 18446744073709551615ULL;
    double d = 1.5;
    float f = 0.25f;
    signed char c = 127;
    unsigned short s = 65535;
    _Bool b = 0;
    int arr[3] = { 1, 2, 3 }, *p = arr;
    struct pair r = { 1, 255 };
    a = ({ i++; }); printf("%d %d\n", a, i);
    a = ({ ++i; }); printf("%d %d\n", a, i);
    a = ({ i--; }); printf("%d %d\n", a, i);
    a = ({ --i; }); printf("%d %d\n", a, i);
    a = ({ i += 200; }); printf("%d %d\n", a, i);
    a = ({ i -= step; }); printf("%d %d\n", a, i);
    a = ({ i += step + 1; }); printf("%d %d\n", a, i);
    a = ({ i = 9; }); printf("%d %d\n", a, i);
    printf("%u\n", ({ u++; }));
    printf("%d\n", ({ u -= 1; }) > 0);
    printf("%lld\n", ({ w++; }));
    printf("%lld\n", ({ w += 3; }));
    printf("%d\n", ({ uw--; }) > 1);
    printf("%.2f %.2f\n", ({ d++; }), ({ f += 1; }));
    printf("%d %d %d\n", ({ c++; }), ({ s++; }), ({ b++; }));
    printf("%d %d %d\n", c, s, b);
    printf("%d\n", *({ p++; })); printf("%d\n", *({ ++p; }));
    printf("%d %d\n", ({ r.a++; }), ({ r.b++; }));
    printf("%d %d\n", ({ arr[1] += 5; }), ({ global--; }));
    printf("%d\n", ({ step, i++; }));
    printf("%d\n", ({ i++, step++; }));
    printf("%d\n", ({ i++; step; }));
    printf("%d\n", ({ int t = i; t++; }));
    printf("%d\n", ({ int t = ({ i++; }); i++; t + ({ i--; }); }));
    printf("%d\n", ({ if (i) { i++; } i--; }));
    printf("%d\n", ({ for (int k = 0; k < 3; k++) i++; i += 1; }));
    printf("%d\n", ({ i += /* ; */ 1; }));
    printf("%d\n", ({ i -= 1 /* ; */; /* } */ }));
    printf("%d\n", ({ { i++; } i++, step -= 1; }));
    printf("%d\n", ({ id(i); }));
    printf("%d\n", ({ (signed char)u; }));
    printf("%d\n", sum(({ i++; }), ({ u++; }), ({ w--; })));
    i = 0; u = 7; a = 0;
    if (({ i++; })) printf("nonzero\n"); else printf("zero %d\n", i);
    while (({ i--; }) && a++ < 5) printf("loop %d\n", i);
    printf("%d\n", ({ i++; }) ? 1 : 2); printf("%d\n", !({ i++; }));
    printf("%d %d\n", ({ i++; }) + ({ step++; }), id(({ --u; })));
    switch (({ i++; })) { case 1: printf("one\n"); break; default: printf("other\n"); }
    return 0;
}
