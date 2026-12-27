/* Microsoft bit-field layout: a field of the same type size that fits shares the open unit, also with an alignment
 * written on it. Linux AArch64 has no ms_struct: GCC and cx ignore it there, so that target prints its own layout and
 * needs the AArch64 reference. */
#include <stdio.h>
#include <string.h>

#define MS __attribute__((ms_struct))
#define AL(n) __attribute__((aligned(n)))

struct MS A { int a : 3; AL(4) int b : 5; int d : 30; char last; };
struct MS B { unsigned a : 3; AL(4) unsigned b : 7; char last; };
struct MS C { long long a : 40; AL(2) long long b : 20; short last; };
struct MS D { char a : 3; AL(4) int b : 5; int c : 4; }; /* another type size opens a unit */
#pragma pack(2)
struct MS E { int a : 3; AL(8) int b : 5; char last; };
#pragma pack()

static struct A sa[2] = {{-1, 7, 1000, 1}, {2, -9, -1, 2}};

static void bytes(const char *n, const void *p, int size) {
    const unsigned char *b = p;
    printf("%s %d:", n, size);
    for (int i = 0; i < size; i++) printf(" %02x", b[i]);
    printf("\n");
}
#define BOTH(t) (int)sizeof(t), (int)_Alignof(t)

int main(void) {
    printf("%d %d, %d %d, %d %d, %d %d, %d %d\n", BOTH(struct A), BOTH(struct B), BOTH(struct C), BOTH(struct D),
           BOTH(struct E));
    bytes("sa", sa, sizeof sa);
    struct B b; struct C c; struct D d; struct E e;
    memset(&b, 0, sizeof b); memset(&c, 0, sizeof c); memset(&d, 0, sizeof d); memset(&e, 0, sizeof e);
    b.b = 127; b.last = 1; bytes("b", &b, sizeof b);
    c.b = -1; c.last = 2; bytes("c", &c, sizeof c);
    d.b = -1; d.c = 5; bytes("d", &d, sizeof d);
    e.b = -1; e.last = 3; bytes("e", &e, sizeof e);
    sa[1].b++; b.b -= 28; c.a = -5; c.b += 6; e.a = -4;
    printf("%d %d %d, %d %d, %d %d, %d %d\n", sa[1].a, sa[1].b, sa[1].d, b.a, b.b, (int)c.a, (int)c.b, e.a, e.b);
    return 0;
}
