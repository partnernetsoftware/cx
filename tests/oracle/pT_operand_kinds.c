/* The operands and conversions beside the ones that C99 refuses for their kind of type (6.5.2.1, 6.5.3.3, 6.5.15,
 * 6.8.4.2, 6.8.6.4), and declarations of one object with a compatible type in several blocks (6.2.7p2). */
#include <stdio.h>

struct S { int k, v : 3; };
union U { int i; float f; };
static int calls;
static void nop(void) { calls++; }
static void relay(void) { return nop(); }
static struct S make(int k) { struct S s; s.k = k; s.v = 1; return s; }
static union U word(void) { union U u; u.i = 4; return u; }
static int sum(struct S s, double d) { return s.k + (int)d; }

extern int shared;
extern int row[];
static int read_shared(void) { extern int shared; { extern int shared; return shared; } }
static int read_row(void) { extern int row[]; extern int row[3]; return row[2]; }
int shared = 11;
int row[3] = {1, 2, 3};

static int chosen(char c) {
    switch (c) { case 'a': return 1; }
    switch (c == 'b') { case 1: return 2; default: return 3; }
}

int main(void) {
    int n = 0, *p = &n;
    n ? (void)0 : nop();
    n ? nop() : (void)1;
    (void)(n ? 1 : 2);
    n || (relay(), 1);
    printf("%d %d %d %d\n", calls, !p, !&n, !main);
    struct S a = make(7), b = n ? a : make(8);
    printf("%d %d %d\n", sum(b, 1), sum(n ? a : b, 1.5f), (1 ? word() : word()).i);
    __typeof__(a.v + 0) wide = 100000;
    __typeof__(+a.v) one = 1;
    double d = n;
    float f = 1;
    void *v = p;
    unsigned char at = 2;
    d += 3;
    printf("%d %.1f %d %d\n", wide + one, d, f && v, f ? 1 : v ? 2 : 3);
    printf("%d %d %d %d %d\n", -at, ~at, +at, !at, row[at]);
    printf("%d %d %d %d %d\n", read_shared(), read_row(), chosen('a'), chosen('b'), chosen('c'));
    return 0;
}
