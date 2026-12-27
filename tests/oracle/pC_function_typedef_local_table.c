/* A local table of pointers to a function type takes an initializer: `F *t[2] = { f, g };`. */
#include <stdio.h>
typedef int F(int);
typedef double D(int, double);
typedef signed char C(int);
typedef const char *N(int);
typedef void V(int);
static int one(int x) { return x + 1; }
static int two(int x) { return x + 2; }
static double sum(int a, double b) { return a + b; }
static signed char low(int x) { return (signed char)(x - 200); }
static const char *name(int x) { static const char letters[] = "abcdef"; return letters + x; }
static int seen;
static void note(int x) { seen += x; }
static int pick(int n) {
    F *t[4] = { one, two, one };
    return t[n] ? t[n](10) : -1;
}
int main(void) {
    F *t[2] = { one, two };
    F *open[] = { two, one, two };
    F *placed[3] = { [2] = two, [0] = &one };
    D *d[2] = { 0, sum };
    C *c[] = { low };
    N *n[2] = { name, name };
    V *v[2] = { note, note };
    printf("%d %d %d\n", t[0](1), t[1](1), (int)sizeof t);
    printf("%d %d %d\n", open[0](1), open[2](5), (int)sizeof open);
    printf("%d %d %d\n", placed[0](1), placed[1] == 0, placed[2](1));
    printf("%g %d %s\n", d[1](4, .5), c[0](100), n[1](2));
    v[1](7);
    printf("%d %d %d %d\n", seen, pick(1), pick(2), pick(3));
    return 0;
}
