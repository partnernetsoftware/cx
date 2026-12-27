/* F30 regression: growable default x86_64 struct table past 538/1022/1076 boundaries,
 * nested struct definitions across realloc growth, and 2D array pointer after 1600+ structs. */
#include <stdio.h>

#define DEF10(P) \
    struct S_##P##_0 { int a; short b; }; \
    struct S_##P##_1 { int a; short b; }; \
    struct S_##P##_2 { int a; short b; }; \
    struct S_##P##_3 { int a; short b; }; \
    struct S_##P##_4 { int a; short b; }; \
    struct S_##P##_5 { int a; short b; }; \
    struct S_##P##_6 { int a; short b; }; \
    struct S_##P##_7 { int a; short b; }; \
    struct S_##P##_8 { int a; short b; }; \
    struct S_##P##_9 { int a; short b; };

#define DEF100(G) \
    DEF10(G##0) DEF10(G##1) DEF10(G##2) DEF10(G##3) DEF10(G##4) \
    DEF10(G##5) DEF10(G##6) DEF10(G##7) DEF10(G##8) DEF10(G##9)

DEF100(A) DEF100(B) DEF100(C) DEF100(D) DEF100(E)
/* Nested struct definitions straddling the 538 initial-capacity realloc boundary */
struct OuterRealloc {
    struct Inner0 { int x; } i0;
    struct Inner1 { int x; } i1;
    struct Inner2 { int x; } i2;
    struct Inner3 { int x; } i3;
    struct Inner4 { int x; } i4;
    struct Inner5 { int x; } i5;
    struct Inner6 { int x; } i6;
    struct Inner7 { int x; } i7;
    struct Inner8 { int x; } i8;
    struct Inner9 { int x; } i9;
    struct Inner10 { int x; } i10;
    struct Inner11 { int x; } i11;
    struct Inner12 { int x; } i12;
    struct Inner13 { int x; } i13;
    struct Inner14 { int x; } i14;
    struct Inner15 { int x; } i15;
    struct Inner16 { int x; } i16;
    struct Inner17 { int x; } i17;
    struct Inner18 { int x; } i18;
    struct Inner19 { int x; } i19;
    struct Inner20 { int x; } i20;
    struct Inner21 { int x; } i21;
    struct Inner22 { int x; } i22;
    struct Inner23 { int x; } i23;
    struct Inner24 { int x; } i24;
    struct Inner25 { int x; } i25;
    struct Inner26 { int x; } i26;
    struct Inner27 { int x; } i27;
    struct Inner28 { int x; } i28;
    struct Inner29 { int x; } i29;
    struct Inner30 { int x; } i30;
    struct Inner31 { int x; } i31;
    struct Inner32 { int x; } i32;
    struct Inner33 { int x; } i33;
    struct Inner34 { int x; } i34;
    struct Inner35 { int x; } i35;
    struct Inner36 { int x; } i36;
    struct Inner37 { int x; } i37;
    struct Inner38 { int x; } i38;
    struct Inner39 { int x; } i39;
    int tail;
};
DEF100(F) DEF100(G) DEF100(H) DEF100(I) DEF100(J)
DEF100(K) DEF100(L) DEF100(M) DEF100(N) DEF100(O)
DEF100(P)

struct S_Final {
    struct S_A0_0 first;
    struct S_P9_9 last;
    long long tag;
};

int main(void) {
    struct S_A0_0 x0;
    struct S_P9_9 x1599;
    struct S_Final fin;
    struct OuterRealloc o;
    x0.a = 10; x0.b = 1;
    x1599.a = 15990; x1599.b = 9;
    o.i0.x = 7; o.i39.x = 39; o.tail = 77;
    fin.first = x0;
    fin.last = x1599;
    fin.tag = (long long)sizeof(struct S_P9_9) * 100 + (long long)sizeof(struct S_Final);
    /* 2D array pointer + typedef Row alias after 1600+ structs (past old sid<=1022 row-shape limit) */
    int mat[3][6];
    mat[2][5] = 42;
    int (*rowp)[6] = mat;
    int mv = rowp[2][5];
    typedef int Row[3];
    int a[2][3];
    Row *rp = a;
    a[0][1] = 13;
    rp[1][0] = 7;
    printf("%d %d %d %lld %d %d\n", fin.first.a + fin.first.b, o.i0.x + o.i39.x + o.tail, fin.last.a + fin.last.b, fin.tag, mv, a[1][0] + a[0][1]);
    return (fin.first.a == 10 && fin.last.a == 15990 && mv == 42 && o.tail == 77 && a[1][0] == 7 && a[0][1] == 13 && sizeof(struct S_Final) == 24) ? 0 : 1;
}
