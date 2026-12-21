/* Semantic matrix for short-circuit conditions (tools/check-tape-cond-branch.cx): "&&", "||", "!" and ?:
 * as conditions of if/while/do/for/?: and as values, with side-effect counters on every operand, over
 * integers of each width, pointers, _Bool, bit-fields and doubles (NaN true, -0.0 false).  The output must
 * equal the C reference's. */
#include <stdio.h>
static int hits;
static int t(int v) { hits++; return v; }
static long long tl(long long v) { hits++; return v; }
static double td(double v) { hits++; return v; }
static void *tp(void *v) { hits++; return v; }
struct bits { unsigned a : 1, b : 3; int c : 5; };
static unsigned long acc;
static void mix(long v) { acc = acc * 131 + (unsigned long)v + (unsigned long)hits * 7; }
int main(void) {
    volatile double zero = 0.0;
    double nan = zero / zero, negz = -0.0;
    long long hi = 1LL << 32;
    unsigned char uc = 0;
    _Bool bl = 1;
    struct bits bf = {1, 0, -3};
    int x = 0, c, i;
    for (int a = 0; a < 3; a++)
        for (int b = 0; b < 3; b++) {
            hits = 0;
            if (t(a) && t(b)) mix(1); else mix(2);
            if (t(a) || t(b)) mix(3); else mix(4);
            if (!(t(a) && t(b))) mix(5);
            if (!t(a) || !t(b)) mix(6);
            if (!!t(a)) mix(7);
            if ((t(a) && t(b)) || (t(b - 1) && t(a - 1))) mix(8);
            if (t(a) && (t(b) || t(a - b))) mix(9);
            if (t(a) ? t(b) : t(b) && t(a)) mix(10);
            if (t(a) ? t(b) : (t(b) && t(a))) mix(11);
            mix(t(a) && t(b));
            mix(t(a) || t(b));
            mix(!t(a));
            mix(t(a) && t(b) ? 20 : 21);
            x = t(a) || t(b) && t(a + b);
            mix(x);
            mix(x++ && t(b));
            mix(x);
            i = 0;
            while (t(i < a) && t(i < b)) i++;
            mix(i);
            i = 0;
            do i++; while (t(i < 3) && (t(a) || t(b)));
            mix(i);
            for (i = 0; t(i < 4) && !(t(i == a) && t(i == b)); i++) {}
            mix(i);
            if ((c = t(a + 'w')) && c != 'x') mix(c);
            if ((t(a), t(b)) && (t(b), t(a))) mix(12);
            if (t(a) && (x = t(b)) != 0) mix(x);
        }
    hits = 0;
    if (td(nan)) mix(30);
    if (!td(nan)) mix(31); else mix(32);
    if (td(negz)) mix(33); else mix(34);
    if (td(negz) || td(nan)) mix(35);
    if (td(nan) && t(1)) mix(36);
    if (!td(negz) && !td(0.0)) mix(37);
    mix(!td(nan));
    mix(td(negz) || td(0.5));
    if (tl(hi)) mix(40);
    if (tl(hi) && tl(hi << 1)) mix(41);
    if (!tl(hi)) mix(42); else mix(43);
    if (uc || bl) mix(44);
    if (!uc && bl) mix(45);
    if (bf.a && !bf.b) mix(46);
    if (bf.c && bf.c < 0) mix(47);
    if (tp(&x) && !tp(0)) mix(48);
    if (tp(0) || tp(&x)) mix(49);
    for (;;) { if (t(1) && hits > 30) break; }
    mix(hits);
    printf("%lu\n", acc);
    return 0;
}
