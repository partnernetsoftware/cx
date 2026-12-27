/* A packed record keeps an alignment written on a bit-field.
 * gcc_struct selects the same layout on Windows. */
#ifdef __clang__
#pragma clang diagnostic ignored "-Wunknown-attributes"
#endif
#include <stdio.h>
#include <string.h>

#define PK __attribute__((packed)) __attribute__((gcc_struct))
#define AL(n) __attribute__((aligned(n)))

struct PK A { char tag; AL(4) int b : 5; int c : 30; char end; };
struct PK B { int a : 3; AL(2) unsigned b : 9; unsigned c : 20; };
struct PK C { AL(8) long long a : 35; char b : 2; };
union PK D { char tag; AL(4) int b : 12; char text[5]; };
static struct A sa = {1, -3, 123456789, 2};
static struct B sb[2] = {{-1, 300, 0xfffff}, {2, 511, 1}};

static void bytes(const char *n, const void *p, int size) {
    const unsigned char *b = p;
    printf("%s %d:", n, size);
    for (int i = 0; i < size; i++) printf(" %02x", b[i]);
    printf("\n");
}
#define BOTH(t) (int)sizeof(t), (int)_Alignof(t)

int main(void) {
    printf("%d %d, %d %d, %d %d, %d %d\n", BOTH(struct A), BOTH(struct B), BOTH(struct C), BOTH(union D));
    bytes("sa", &sa, sizeof sa);
    bytes("sb", sb, sizeof sb);
    struct A a;
    struct B b;
    struct C c;
    memset(&a, 0, sizeof a); memset(&b, 0, sizeof b); memset(&c, 0, sizeof c);
    a.b = -1; bytes("a.b", &a, sizeof a); a.c = -1; bytes("a.c", &a, sizeof a); a.end = 3;
    b.b = 511; bytes("b.b", &b, sizeof b); b.c = 0xfffff; bytes("b.c", &b, sizeof b);
    c.a = -1; bytes("c.a", &c, sizeof c); c.b = 1; c.a += 5;
    a.c = 7; a.c <<= 3; b.b -= 12; sb[1].a--; sb[1].c ^= 0x55555;
    printf("%d %d %d %d, %d %d %d, %d %d %d %d %d\n", a.tag, a.b, a.c, a.end, b.a, b.b, b.c, (int)c.a, c.b, sb[1].a,
           sb[1].b, sb[1].c);
    return 0;
}
