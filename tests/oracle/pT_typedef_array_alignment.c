// covers: C11-6.7.5
/* _Alignas in front of an array typedef or of __typeof__ of an array aligns each object of the declaration. */
#include <stdio.h>
#include <stddef.h>
typedef int Row[5];
typedef struct { int a; char b; } Pair;
typedef Pair Pairs[3];

static int off(const void *p, int align) { return (int)((size_t)p % (size_t)align); }

int main(void) {
    int plain[2][3] = {{1, 2, 3}, {4, 5, 6}};
    char gap = 1;
    _Alignas(32) Row a = {1, 2}, b = {3};
    char gap2 = 2;
    _Alignas(64) Row c[2] = {{4}, {5, 6}};
    _Alignas(64) Pairs d = {{7, 'x'}};
    char gap3 = 3;
    _Alignas(64) Row *e = c;
    char gap4 = 4;
    _Alignas(32) __typeof__(plain) f = {{8}};
    static char gap5 = 5;
    static _Alignas(32) Row g;
    static char gap6 = 6;
    static _Alignas(64) Row h[2] = {{9}};

    printf("%d %d %d %d\n", off(a, 32), off(b, 32), off(c, 64), off(d, 64));
    printf("%d %d %d %d\n", off(&e, 64), off(f, 32), off(g, 32), off(h, 64));
    g[4] = 10;
    printf("%d %d %d %d %d %d %d %d\n", a[1], b[0], c[1][1], d[0].a, e[1][0], f[0][0], g[4], h[0][0]);
    printf("%d %d %d\n", plain[1][2], gap + gap2 + gap3 + gap4, gap5 + gap6);
    printf("%d %d\n", sizeof a == 5 * sizeof(int), sizeof c == 10 * sizeof(int));
    return 0;
}
