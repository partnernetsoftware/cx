#include <stdarg.h>
#include <stdio.h>

typedef struct { unsigned char a; } s1_t;
typedef struct { unsigned short a; } s2_t;
typedef struct { unsigned int a; } s4_t;
typedef struct { long a; } s8_t;
typedef struct { int a, b, c; } s12_t;
typedef struct { long a, b; } s16_t;
typedef struct { long a, b, c; } s24_t;
typedef struct { long a[129]; } s1032_t;

static s1_t    mk1(unsigned char a)            { s1_t    r; r.a = a; return r; }
static s2_t    mk2(unsigned short a)           { s2_t    r; r.a = a; return r; }
static s4_t    mk4(unsigned int a)             { s4_t    r; r.a = a; return r; }
static s8_t    mk8(long a)                     { s8_t    r; r.a = a; return r; }
static s12_t   mk12(int a, int b, int c)       { s12_t   r; r.a = a; r.b = b; r.c = c; return r; }
static s16_t   mk16(long a, long b)            { s16_t   r; r.a = a; r.b = b; return r; }
static s24_t   mk24(long a, long b, long c)    { s24_t   r; r.a = a; r.b = b; r.c = c; return r; }
static s1032_t mk1032(long v) {
    s1032_t r;
    r.a[0] = v;
    r.a[64] = v + 10;
    r.a[128] = v + 20;
    return r;
}

static s8_t rec_s8(int n) {
    if (n <= 0) return mk8(100);
    s8_t prev = rec_s8(n - 1);
    return mk8(prev.a + n);
}

static int check_p9(void *a, int b, const void *c, s8_t d, int e, int f, int g, int h, int i) {
    (void)a; (void)c;
    if (b != 3 || d.a != 333 || e != 5 || f != 6 || g != 7 || h != 8 || i != 9) return 1;
    return 0;
}

static int check_p12(void *a, int b, const void *c, s8_t d, int e, const void *f, int g,
                     const void *h, const void *i, int j, char *k, long l) {
    (void)a; (void)c; (void)f; (void)h; (void)i; (void)k;
    if (b != 3 || d.a != 222 || e != -7 || g != 0 || j != 2 || l != 160) return 2;
    return 0;
}

static int check_sizes(s1_t a, s2_t b, s4_t c, s8_t d, s12_t e, s16_t f, s24_t g,
                       int h, int i, s8_t j, s16_t k, s24_t l) {
    if (a.a != 0x5a) return 10;
    if (b.a != 0x1234) return 11;
    if (c.a != 0x12345678u) return 12;
    if (d.a != 444) return 13;
    if (e.a != 1 || e.b != 2 || e.c != 3) return 14;
    if (f.a != 10 || f.b != 20) return 15;
    if (g.a != 100 || g.b != 200 || g.c != 300) return 16;
    if (h != 80 || i != 90) return 17;
    if (j.a != 555) return 18;
    if (k.a != 666 || k.b != 777) return 19;
    if (l.a != 888 || l.b != 999 || l.c != 1111) return 20;
    return 0;
}

static int check_17(s8_t a1, s8_t a2, s8_t a3, s8_t a4, s8_t a5, s8_t a6, s8_t a7, s8_t a8,
                    s8_t a9, s8_t a10, s8_t a11, s8_t a12, s8_t a13, s8_t a14, s8_t a15, s8_t a16, s8_t a17) {
    if (a1.a != 1 || a2.a != 2 || a3.a != 3 || a4.a != 4 || a5.a != 5 || a6.a != 6 ||
        a7.a != 7 || a8.a != 8 || a9.a != 9 || a10.a != 10 || a11.a != 11 || a12.a != 12 ||
        a13.a != 13 || a14.a != 14 || a15.a != 15 || a16.a != 16 || a17.a != 17) return 25;
    return 0;
}

static int check_two_1032(s1032_t x, s1032_t y) {
    if (x.a[0] != 1 || x.a[64] != 11 || x.a[128] != 21) return 26;
    if (y.a[0] != 2 || y.a[64] != 12 || y.a[128] != 22) return 27;
    return 0;
}

static int check_var(int tag, s8_t d, int n, ...) {
    va_list ap;
    int sum = 0;
    if (tag != 7 || d.a != 98765) return 30;
    va_start(ap, n);
    for (int i = 0; i < n; i++) sum += va_arg(ap, int);
    va_end(ap);
    return sum == 55 ? 0 : 31;
}

/* All 7 struct sizes individually crossing AAPCS64 register/stack boundary at pos 7, 8, 9 + following scalars */
#define DEF_BND(TAG, TY, OK) \
static int bnd7_##TAG(long a1, long a2, long a3, long a4, long a5, long a6, TY v, long s8, long s9) { \
    if (a1!=1||a2!=2||a3!=3||a4!=4||a5!=5||a6!=6||!(OK)||s8!=88||s9!=99) return 40; \
    return 0; \
} \
static int bnd8_##TAG(long a1, long a2, long a3, long a4, long a5, long a6, long a7, TY v, long s9, long s10) { \
    if (a1!=1||a2!=2||a3!=3||a4!=4||a5!=5||a6!=6||a7!=7||!(OK)||s9!=99||s10!=100) return 41; \
    return 0; \
} \
static int bnd9_##TAG(long a1, long a2, long a3, long a4, long a5, long a6, long a7, long a8, TY v, long s10, long s11) { \
    if (a1!=1||a2!=2||a3!=3||a4!=4||a5!=5||a6!=6||a7!=7||a8!=8||!(OK)||s10!=100||s11!=111) return 42; \
    return 0; \
}

DEF_BND(s1,  s1_t,  v.a == 0x5a)
DEF_BND(s2,  s2_t,  v.a == 0x1234)
DEF_BND(s4,  s4_t,  v.a == 0x12345678u)
DEF_BND(s8,  s8_t,  v.a == 444)
DEF_BND(s12, s12_t, v.a == 1 && v.b == 2 && v.c == 3)
DEF_BND(s16, s16_t, v.a == 10 && v.b == 20)
DEF_BND(s24, s24_t, v.a == 100 && v.b == 200 && v.c == 300)

int main(void) {
    char k[4] = {0};
    int rc;
    if (sizeof(s1_t) != 1 || sizeof(s2_t) != 2 || sizeof(s4_t) != 4 || sizeof(s8_t) != 8 ||
        sizeof(s12_t) != 12 || sizeof(s16_t) != 16 || sizeof(s24_t) != 24 || sizeof(s1032_t) != 1032) return 50;
    if ((rc = check_p9(0, 3, 0, mk8(333), 5, 6, 7, 8, 9)) != 0) return rc;
    if ((rc = check_p12(0, 3, 0, mk8(222), -7, 0, 0, 0, 0, 2, k, 160)) != 0) return rc;
    if ((rc = check_sizes(mk1(0x5a), mk2(0x1234), mk4(0x12345678u), mk8(444),
                          mk12(1, 2, 3), mk16(10, 20), mk24(100, 200, 300),
                          80, 90, mk8(555), mk16(666, 777), mk24(888, 999, 1111))) != 0) return rc;
    if ((rc = bnd7_s1(1,2,3,4,5,6, mk1(0x5a), 88, 99)) != 0) return rc;
    if ((rc = bnd8_s1(1,2,3,4,5,6,7, mk1(0x5a), 99, 100)) != 0) return rc;
    if ((rc = bnd9_s1(1,2,3,4,5,6,7,8, mk1(0x5a), 100, 111)) != 0) return rc;
    if ((rc = bnd7_s2(1,2,3,4,5,6, mk2(0x1234), 88, 99)) != 0) return rc;
    if ((rc = bnd8_s2(1,2,3,4,5,6,7, mk2(0x1234), 99, 100)) != 0) return rc;
    if ((rc = bnd9_s2(1,2,3,4,5,6,7,8, mk2(0x1234), 100, 111)) != 0) return rc;
    if ((rc = bnd7_s4(1,2,3,4,5,6, mk4(0x12345678u), 88, 99)) != 0) return rc;
    if ((rc = bnd8_s4(1,2,3,4,5,6,7, mk4(0x12345678u), 99, 100)) != 0) return rc;
    if ((rc = bnd9_s4(1,2,3,4,5,6,7,8, mk4(0x12345678u), 100, 111)) != 0) return rc;
    if ((rc = bnd7_s8(1,2,3,4,5,6, mk8(444), 88, 99)) != 0) return rc;
    if ((rc = bnd8_s8(1,2,3,4,5,6,7, mk8(444), 99, 100)) != 0) return rc;
    if ((rc = bnd9_s8(1,2,3,4,5,6,7,8, mk8(444), 100, 111)) != 0) return rc;
    if ((rc = bnd7_s12(1,2,3,4,5,6, mk12(1,2,3), 88, 99)) != 0) return rc;
    if ((rc = bnd8_s12(1,2,3,4,5,6,7, mk12(1,2,3), 99, 100)) != 0) return rc;
    if ((rc = bnd9_s12(1,2,3,4,5,6,7,8, mk12(1,2,3), 100, 111)) != 0) return rc;
    if ((rc = bnd7_s16(1,2,3,4,5,6, mk16(10,20), 88, 99)) != 0) return rc;
    if ((rc = bnd8_s16(1,2,3,4,5,6,7, mk16(10,20), 99, 100)) != 0) return rc;
    if ((rc = bnd9_s16(1,2,3,4,5,6,7,8, mk16(10,20), 100, 111)) != 0) return rc;
    if ((rc = bnd7_s24(1,2,3,4,5,6, mk24(100,200,300), 88, 99)) != 0) return rc;
    if ((rc = bnd8_s24(1,2,3,4,5,6,7, mk24(100,200,300), 99, 100)) != 0) return rc;
    if ((rc = bnd9_s24(1,2,3,4,5,6,7,8, mk24(100,200,300), 100, 111)) != 0) return rc;
    if ((rc = check_17(mk8(1), mk8(2), mk8(3), mk8(4), mk8(5), mk8(6), mk8(7), mk8(8),
                       mk8(9), mk8(10), mk8(11), mk8(12), mk8(13), mk8(14), mk8(15), mk8(16), mk8(17))) != 0) return rc;
    if ((rc = check_two_1032(mk1032(1), mk1032(2))) != 0) return rc;
    if (rec_s8(6).a != 121) return 28;
    {
        struct { s8_t (*f)(long); } t;
        s8_t (*fp)(long) = mk8;
        s8_t (*arr[1])(long) = { mk8 };
        t.f = mk8;
        if (t.f(123).a != 123) return 29;
        if ((*fp)(456).a != 456) return 32;
        if (arr[0](789).a != 789) return 33;
    }
    if ((rc = check_var(7, mk8(98765), 10, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10)) != 0) return rc;
    puts("ARM64_STRUCT_SRET_ARGS PASS");
    return 0;
}
