/* #pragma pack together with a packed attribute: bit-fields follow the pragma, the other members are packed.
 * Values, neighbours and object bytes. The size of U2 is in pT_bitfield_pack_union.c. */
#include <stdio.h>
#include <string.h>
#include <stddef.h>

#define PK __attribute__((packed))
#pragma pack(4)
typedef struct PK { int a : 3; int b : 30; } A4;
typedef struct PK { char x; unsigned b : 20; int c : 20; short d; } B4;
#pragma pack(2)
typedef struct PK { char x; int b : 20; long long c : 33; int d; } C2;
typedef union PK { int a : 12; signed char b; } U2;
#pragma pack(1)
typedef struct PK { int a : 3; int b : 30; char c; } D1;
#pragma pack(8)
typedef struct PK { char c; long long b : 40; short d; } E8;
typedef struct PK { char c; int d; short e; } N8;
#pragma pack()
typedef struct PK { char x; int b : 20; int c : 20; } F0;
typedef struct { char k; A4 a[2]; C2 c; char z; } Outer;

static A4 ga[2] = {{-3, 123456}, {2, -7}};
static B4 gb = {1, 0xabcde, -5, 77};
static C2 gc = {9, -100000, 0xffffffffLL, 31};

static void bytes(const char *n, const void *p, int size) {
    const unsigned char *b = p;
    printf("%s %d:", n, size);
    for (int i = 0; i < size; i++) printf(" %02x", b[i]);
    printf("\n");
}
static E8 pass(E8 e, A4 a) { e.b += a.b; e.d = (short)(e.d - a.a); return e; }

int main(void) {
    printf("%d %d %d %d %d %d %d\n", (int)sizeof(A4), (int)sizeof(B4), (int)sizeof(C2),
           (int)sizeof(D1), (int)sizeof(E8), (int)sizeof(N8), (int)sizeof(F0));
    printf("%d %d %d %d %d %d\n", (int)_Alignof(A4), (int)_Alignof(C2), (int)_Alignof(D1), (int)_Alignof(E8),
           (int)_Alignof(N8), (int)sizeof(Outer));
    printf("%d %d %d %d\n", (int)offsetof(B4, d), (int)offsetof(C2, d), (int)offsetof(E8, d), (int)offsetof(Outer, c));
    bytes("ga", ga, sizeof ga); bytes("gb", &gb, sizeof gb); bytes("gc", &gc, sizeof gc);
    Outer o;
    memset(&o, 0, sizeof o);
    o.k = 1; o.a[0].a = -1; o.a[0].b = 536870911; o.a[1].b = -5; o.c.b = -1; o.c.c = -2; o.c.d = 0x01020304; o.z = 9;
    o.a[1].b += 3; o.c.b--; o.c.c *= 4;
    bytes("o", &o, sizeof o);
    printf("%d %d %d %d %lld %d %d\n", o.a[0].a, o.a[0].b, o.a[1].b, o.c.b, (long long)o.c.c, o.c.d, o.z);
    o.c.c = 805306367; o.c.c <<= 2; /* 3221225468 needs all 32 value bits of the field */
    bytes("s", &o.c, sizeof o.c); printf("%lld %d %d\n", (long long)o.c.c, o.c.b, o.c.d);
    E8 e;
    memset(&e, 0, sizeof e);
    e.c = 3; e.b = -400000000000LL; e.d = 55;
    e = pass(e, ga[0]);
    printf("%d %lld %d\n", e.c, (long long)e.b, e.d);
    U2 u;
    memset(&u, 0, sizeof u);
    u.a = -9;
    printf("%d %d\n", u.a, u.b);
    return 0;
}
