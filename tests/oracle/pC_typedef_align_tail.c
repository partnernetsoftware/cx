/* An aligned attribute after the name of a record typedef aligns members and objects of that type. */
#include <stdio.h>

typedef struct { float v[4]; } Vec __attribute__((aligned(16)));
typedef struct { char c[32]; } Line __attribute__((aligned(32)));
typedef struct { int a, b; } Same __attribute__((aligned(4)));
struct K { char c; Vec v; };
struct L { char c; Line l; };
struct S { char c; Same s; };

static char g0;
Vec g1[2] = { { { 1, 2, 3, 4 } }, { { 5, 6, 7, 8 } } };
Line g2;

static int off(void *p, int n) { return (int)((unsigned long long)p % (unsigned)n); }

int main(void) {
    char c = 1;
    Vec x = { { 9, 10, 11, 12 } };
    Vec y;
    y = x;
    g0 = c;
    printf("%d %d %d\n", (int)sizeof(struct K), (int)sizeof(struct L), (int)sizeof(struct S));
    printf("%d %d %d\n", (int)sizeof(Vec), (int)sizeof(Line), (int)sizeof(Same));
    printf("%d %d %d %d %d\n", off(&g1[0], 16), off(&g1[1], 16), off(&g2, 16), off(&x, 16), off(&y, 16));
    printf("%d %d %d\n", (int)g1[1].v[2], (int)y.v[3], g0);
    return 0;
}
