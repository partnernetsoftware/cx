/* A zero-width _Bool bit-field ends the byte: _Bool holds one bit, but its unit is a byte. */
#include <stdio.h>
#include <string.h>
struct A { signed char a : 6; _Bool : 0; signed char b : 2; };
struct B { unsigned char a : 3; _Bool : 0; unsigned char b : 4; _Bool c : 1; };
#pragma pack(push, 1)
struct P { signed char a : 6; _Bool : 0; signed char b : 5; };
#pragma pack(pop)
static struct A ga = {5, 1};
static void dump(const void *p, int n) {
    const unsigned char *b = p;
    printf("%d:", n);
    for (int i = 0; i < n; i++) printf(" %02x", b[i]);
    printf("\n");
}
int main(void) {
    struct A a;
    struct B b;
    struct P p[2];
    memset(&a, 0, sizeof a); memset(&b, 0, sizeof b); memset(p, 0, sizeof p);
    a.a = -3; a.b = 1;
    b.a = 5; b.b = 9; b.c = 1;
    p[1].a = 7; p[1].b = -2;
    dump(&ga, sizeof ga); dump(&a, sizeof a); dump(&b, sizeof b); dump(p, sizeof p);
    printf("%d %d %d %d %d\n", a.a, a.b, b.a, b.b, p[1].b);
    return 0;
}
