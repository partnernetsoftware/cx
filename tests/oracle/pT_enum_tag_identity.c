/* The type of an enumeration belongs to its tag in the scope of the declaration:
 * unsigned int without a negative enumerator, int with one, as GCC types it. */
#include <stdio.h>

#define N8(a) enum a##0 { a##A = -1 }; enum a##1 { a##B = -1 }; enum a##2 { a##C = -1 }; enum a##3 { a##D = -1 }; \
    enum a##4 { a##E = -1 }; enum a##5 { a##F = -1 }; enum a##6 { a##G = -1 }; enum a##7 { a##H = -1 };
N8(n0) N8(n1) N8(n2) N8(n3) N8(n4) N8(n5) N8(n6) N8(n7) N8(n8)

static enum later *g_later;
static enum after *g_after;
enum plain { P0, P1 };
enum { LONE = -1 };                 /* no tag: enum plain stays unsigned */
enum minus { M1 = -1, M0 };
enum { LONE2 };
enum fresh { F0, F1 } g_fresh = -1;
static enum { S1 = -1, S0 } g_signed = -1;
static enum { U0, U1 } g_plain = -1;
struct record { enum plain a; enum minus b; enum plain c : 3; enum minus d : 3; };
static struct record g_record = { -1, -1, 7, -1 };
enum later { L1 = -1, L0 };
enum after { A0, A1 };

static int below(void) { return *g_later < 0; }
static int above(void) { return *g_after < 0; }

static int inner_plain(void) {
    enum minus { U };
    enum minus u = -1;
    struct { enum minus a; enum minus b : 3; } s = { -1, 7 };
    return (u < 0) * 100 + (s.a < 0) * 10 + (s.b < 0);
}
static int inner_minus(void) {
    enum plain { V = -4 };
    enum plain v = V;
    int r = v < 0;
    {
        typedef enum plain { W } deep;
        enum plain w = -1;
        deep d = -1;
        r = r * 100 + (w < 0) * 10 + (d < 0);
    }
    v = V;
    return r * 10 + (v < 0);
}

int main(void) {
    enum plain p = -1;
    enum minus m = -1;
    enum n77 far = -1;
    enum n07 near = -1;
    enum later l = -1;
    enum after a = -1;
    g_later = &l;
    g_after = &a;
    printf("%d %d %d %d\n", p < 0, m < 0, far < 0, near < 0);
    printf("%d %d\n", inner_plain(), inner_minus());
    p = -1; m = -1;
    printf("%d %d\n", p < 0, m < 0);
    printf("%d %d %d\n", g_fresh < 0, g_signed < 0, g_plain < 0);
    printf("%d %d %d %d\n", g_record.a < 0, g_record.b < 0, g_record.c - 8 < 0, g_record.d < 0);
    printf("%d %d %d %d\n", below(), above(), l < 0, a < 0);
    printf("%lld %lld\n", (long long)p, (long long)m);
    return 0;
}
