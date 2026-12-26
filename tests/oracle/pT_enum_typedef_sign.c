/* The type of an enumeration with a negative constant is signed, also through a typedef, a member or a function type at
   file scope, and where a constant needs sizeof. A negative constant of one enumeration does not change another one. */
#include <stdio.h>

enum code { OK, BUSY = 5, FAIL = -7, LOST };
typedef enum code Code;
typedef const enum code Fixed;
typedef Code Again;
typedef enum code Row[2];
typedef enum code *Ref;
typedef enum code (*Fn)(enum code);
typedef struct { enum code m; Code c; Code row[2]; } Rec;

enum sized { S0 = -(int)sizeof(int), S1 };
typedef enum sized Sized;
typedef struct { Sized m; enum sized n; } SizedRec;

enum late { L0 = 1, L1 = (int)sizeof(Rec) - 100, L2 };
typedef enum late Late;

enum plain { P0, P1 };
enum { STRAY = -1 };
typedef enum plain Plain;

enum many {
    M1 = -1, M2 = -2, M3 = -3, M4 = -4, M5 = -5, M6 = -6, M7 = -7, M8 = -8, M9 = -9, M10 = -10, M11 = -11, M12 = -12,
    M13 = -13, M14 = -14, M15 = -15, M16 = -16, M17 = -17, M18 = -18, M19 = -19, M20 = -20, M21 = -21, M22 = -22,
    M23 = -23, M24 = -24, M25 = -25, M26 = -26, M27 = -27, M28 = -28, M29 = -29, M30 = -30, M31 = -31, M32 = -32,
    M33 = -33, M34 = -34, M35 = -35, M36 = -36, M37 = -37, M38 = -38, M39 = -39, M40 = -40, M41 = -41, M42 = -42,
    M43 = -43, M44 = -44, M45 = -45, M46 = -46, M47 = -47, M48 = -48, M49 = -49, M50 = -50, M51 = -51, M52 = -52,
    M53 = -53, M54 = -54, M55 = -55, M56 = -56, M57 = -57, M58 = -58, M59 = -59, M60 = -60, M61 = -61, M62 = -62,
    M63 = -63, M64 = -64, M65 = -65
};
/* 66 more signed enumerations, two of them with a constant that needs sizeof */
#define E(n) enum tag##n { T##n = -1 };
#define L(n) enum tag##n { T##n = -(int)sizeof(char) };
#define E8(n) E(n##0) E(n##1) E(n##2) E(n##3) E(n##4) E(n##5) E(n##6) E(n##7)
E8(0) E8(1) E8(2) E8(3) E8(4) E8(5) E8(6)
E(70) E(71) E(72) E(73) E(74) E(75) L(76) L(77)
enum tag_last { TLAST = -1 };
typedef enum tag75 Tag64;
typedef enum tag76 Tag65;
typedef enum tag77 Tag66;
typedef enum tag_last TagLast;

enum after { A0 = -1, A1 };
typedef enum after After;

static Code g = FAIL;
static Code ga[2] = {OK, LOST};
static Rec gr = {FAIL, LOST, {OK, FAIL}};

static Code same(Code c) { return c; }
static enum code tagged(enum code c) { return c; }
static int failed(Code c) { return c < 0; }

/* All 63 characters of a tag count: the last one is the only difference, once signed first and once unsigned first. */
enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four_a { SA0, SA1 = -1 };
enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four_b { SB0, SB1 };
enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four2c { SC0, SC1 };
enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four2d { SD0, SD1 = -1 };
typedef enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four_a LongA;
typedef enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four_b LongB;
typedef enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four2c LongC;
typedef enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four2d LongD;
static int long_tags(void) {
    enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four_a a = SA1;
    enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four_b b = SB0 - 1;
    enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four2c c = SC0 - 1;
    enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four2d d = SD1;
    LongA ta = SA1;
    LongB tb = (LongB)-1;
    LongC tc = (LongC)-1;
    LongD td = SD1;
    printf("long %d %d %d %d\n", a < 0, b < 0, c < 0, d < 0);
    return (ta < 0) + 2 * (tb < 0) + 4 * (tc < 0) + 8 * (td < 0);
}
int main(void) {
    int i = 1;
    Code c = FAIL;
    Code a[2] = {OK, LOST};
    Code *p = a;
    Again n = LOST;
    Fixed x = FAIL;
    Row row = {OK, FAIL};
    Ref r = &row[1];
    Fn f = tagged;
    Rec s = gr;
    Rec *q = &s;
    Sized z = S0;
    SizedRec zr = {S0, S1};
    Late late = L1;
    After after = A0;
    enum after direct = A0;
    enum plain e = (enum plain)-1;
    Plain pl = (Plain)-1;
    double d = p[i];
    long l = c;

    printf("local %d %d %d %d %d\n", c < 0, a[i] < 0, *(p + 1) < 0, n < 0, x < 0);
    printf("types %d %d %d\n", row[i] < 0, *r < 0, f(FAIL) < 0);
    printf("record %d %d %d %d %d\n", s.m < 0, s.c < 0, q->m < 0, q->row[i] < 0, gr.c < 0);
    printf("file %d %d\n", g < 0, ga[i] < 0);
    printf("calls %d %d\n", same(FAIL) < 0, failed(LOST));
    printf("values %g %ld %d %d %d\n", d, l, c / 2, c >> 1, c < OK);
    printf("cast %d %ld\n", (Code)-7 < 0, (long)(Code)-7);
    printf("sizeof %d %d %d %d\n", z < 0, zr.m < 0, zr.n < 0, late < 0);
    printf("other %d %d\n", e < 0, pl < 0);
    printf("many %d %d\n", after < 0, direct < 0);
    Tag64 t64 = T75;
    Tag65 t65 = T76;
    Tag66 t66 = T77;
    TagLast last = TLAST;
    enum tag00 first = T00;
    printf("tags %d %d %d %d %d\n", t64 < 0, t65 < 0, t66 < 0, last < 0, first < 0);
    {
        enum plain { Q0 = -1 };
        enum plain inner = Q0;
        enum code { R0, R1 };
        enum code positive = (enum code)-1;
        printf("block %d %d\n", inner < 0, positive < 0);
    }
    e = (enum plain)-1;
    enum code outer = FAIL;
    printf("after the block %d %d\n", e < 0, outer < 0);
    printf("long types %d\n", long_tags());
    return 0;
}
