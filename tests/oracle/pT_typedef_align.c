/* An aligned attribute on a typedef is part of the named type: before, after and behind the type, and after
   the declarator; for scalars, records, arrays and pointers; above and below the natural alignment. */
#include <stdarg.h>
#include <stdio.h>

#define A16 __attribute__((aligned(16)))
#define A32 __attribute__((__aligned__(32)))

struct S { int a; };
typedef A16 int I1;
typedef int A16 I2;
typedef int I3 A16;
typedef char C4 A32;
typedef double D5 A32;
typedef struct { int a; } A16 R1;
typedef struct { int a; } R2 A16;
typedef A16 struct { int a; } R3;
typedef struct S R4 A16;
typedef struct S A16 R5;
typedef int V1[4] A16;
typedef int A16 V2[4];
typedef int *P1 A16;
typedef A16 int M1, *M2;
typedef I2 N1;
typedef I2 N2 __attribute__((aligned(4)));
typedef int L1 __attribute__((aligned(1)));
typedef long long L2 __attribute__((aligned(4)));
typedef struct { char c; int a; } L3 __attribute__((aligned(1)));

#define SHOW(t) do { struct K { char c; t v; }; struct K k[2]; \
    printf("%-3s %d %d %d %d\n", #t, (int)sizeof(struct K), (int)__alignof__(struct K), (int)__alignof__(t), \
           (int)((char *)&k[1].v - (char *)&k[0])); } while (0)

struct Last { char c; I2 a, *p; const I3 b; I1 d; _Alignas(I2) char e; };
struct Bits { char c; I2 b : 3; I2 d : 30; } __attribute__((gcc_struct));
struct Zero { char c; I2 : 0; char e; } __attribute__((gcc_struct));
struct Field { char c; I2 b : 3; int d : 3 A16; int : 0 A32; char e; } __attribute__((gcc_struct));
struct Packed { char c; I2 b : 3; I2 : 0; char e; } __attribute__((gcc_struct, packed));

static char g0 = 1;
static I2 g1 = 7;
static char g2 = 2;
R2 g3 = { 8 };
extern D5 g4;
D5 g4 = 9;
V2 g5[2] = { { 1, 2, 3, 4 }, { 5, 6, 7, 8 } };

static int off(const volatile void *p, int n) { return (int)((unsigned long long)p % (unsigned)n); }

/* gcc for aarch64 leaves a parameter at the 16 bytes of the stack, so its answer for 32 depends on where the stack
   starts (the size of the environment is enough); clang and cx align the parameter.  gcc for Windows does the same on
   x86_64.  cx is held to 32. */
#if (defined __aarch64__ || defined _WIN32) && !defined __cx__
#define PARAM32 16
#else
#define PARAM32 32
#endif

static int params(int n, I2 a, char c, D5 d, R2 r, const I3 e) {
    a += c;
    return n + a + (int)d + r.a + e + off(&a, 16) + off(&d, PARAM32) + off(&r, 16) + off(&e, 16) + (int)__alignof__(a);
}

static int list(int n, ...) {
    va_list a;
    va_start(a, n);
    int s = va_arg(a, int);
    s = s * 10 + va_arg(a, I2);
    s = s * 10 + va_arg(a, int);
    va_end(a);
    return s;
}

int main(void) {
    SHOW(I1); SHOW(I2); SHOW(I3); SHOW(C4); SHOW(D5);
    SHOW(R1); SHOW(R2); SHOW(R3); SHOW(R4); SHOW(R5);
    SHOW(V1); SHOW(V2); SHOW(P1); SHOW(M1); SHOW(M2);
    SHOW(N1); SHOW(N2); SHOW(L1); SHOW(L2); SHOW(L3);
    printf("%d %d %d %d\n", (int)sizeof(I2), (int)sizeof(R2), (int)sizeof(V2), (int)sizeof(struct Last));
    printf("%d %d\n", (int)sizeof(struct Bits), (int)__alignof__(struct Bits));
    struct { struct Zero z; struct Field f; struct Packed p; } in = { .z.e = 1, .f.b = 2, .f.d = 3, .f.e = 4, .p.b = 1, .p.e = 5 };
    printf("%d %d %d\n", (int)sizeof in.z, (int)__alignof__(struct Zero), (int)(&in.z.e - (char *)&in.z));
    printf("%d %d %d %d %d\n", (int)sizeof in.f, (int)__alignof__(struct Field), (int)(&in.f.e - (char *)&in.f), in.f.b, in.f.d);
    printf("%d %d %d %d\n", (int)sizeof in.p, (int)__alignof__(struct Packed), (int)(&in.p.e - (char *)&in.p), in.p.b);

    char c = 1;
    I2 x = 2;
    char d = 3;
    R2 y = { 4 };
    static char e = 5;
    static I3 z = 6;
    __typeof__(I2) t = 7;
    D5 f = 10;
    I2 *p = &x;
    printf("%d %d %d %d %d\n", off(&x, 16), off(&y, 16), off(&z, 16), off(&t, 16), off(&f, 32));
    printf("%d %d %d %d\n", (int)__alignof__(x), (int)__alignof__(y), (int)__alignof__(z), (int)__alignof__(p));
    printf("%d %d %d %d %d\n", off(&g1, 16), off(&g3, 16), off(&g4, 32), off(g5, 16), off(&(I2){ 1 }, 16));
    printf("%d %d %d %d %d\n", (int)__alignof__(g1), (int)__alignof__(g3), g1, g3.a, g5[1][2]);
    printf("%d\n", c + *p + d + y.a + e + z + t + (int)f + (int)g4 + g0 + g2);
    printf("%d %d\n", params(1000, x, 1, f, y, z), list(0, 1, x, 3));

    struct { char c; L1 v; } low = { 1, 11 };
    L1 *at = &low.v;
    printf("%d %d\n", *at, (int)sizeof low);
    typedef int B1 A16;
    struct K { char c; B1 v; };
    printf("%d %d\n", (int)sizeof(struct K), (int)__alignof__(B1));
    return 0;
}
