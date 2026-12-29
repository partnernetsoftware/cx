/* C99 5.2.4.1: at least 127 levels of blocks, here of loops and switches, 63 levels of records within a record; and
 * 256 levels of braces, the limit of cx (tools/check-tape-refusals.cx has one more).  Each level counts, so that one that is left too early or too late shows. */
#include <stdio.h>
#include <string.h>

#define FOR(...) for (int i = 0; i < 2; i++) { if (i) continue; __VA_ARGS__ n++; }
#define WHILE(...) while (1) { __VA_ARGS__ n++; break; }
#define DO(...) do { __VA_ARGS__ n++; if (n) continue; n = -1000; } while (0);
#define SWITCH(...) switch (n >= 0) { case 1: __VA_ARGS__ n++; break; default: n = -1000; }
#define MIX(...) FOR(WHILE(DO(SWITCH(__VA_ARGS__))))

#define FOR4(...) FOR(FOR(FOR(FOR(__VA_ARGS__))))
#define FOR16(...) FOR4(FOR4(FOR4(FOR4(__VA_ARGS__))))
#define WHILE4(...) WHILE(WHILE(WHILE(WHILE(__VA_ARGS__))))
#define WHILE16(...) WHILE4(WHILE4(WHILE4(WHILE4(__VA_ARGS__))))
#define DO4(...) DO(DO(DO(DO(__VA_ARGS__))))
#define DO16(...) DO4(DO4(DO4(DO4(__VA_ARGS__))))
#define SWITCH4(...) SWITCH(SWITCH(SWITCH(SWITCH(__VA_ARGS__))))
#define SWITCH16(...) SWITCH4(SWITCH4(SWITCH4(SWITCH4(__VA_ARGS__))))
#define MIX4(...) MIX(MIX(MIX(MIX(__VA_ARGS__))))
#define TO127(M16, M4, M, ...) M16(M16(M16(M16(M16(M16(M16(M4(M4(M4(M(M(M(__VA_ARGS__)))))))))))))

/* a level of the record, of its braces, of the designators */
#define R(...) struct { __VA_ARGS__ s; int b; }
#define B(...) {__VA_ARGS__, 1}
#define E(...) __VA_ARGS__, 1
#define S(...) __VA_ARGS__.s
#define R4(...) R(R(R(R(__VA_ARGS__))))
#define B4(...) B(B(B(B(__VA_ARGS__))))
#define E4(...) E(E(E(E(__VA_ARGS__))))
#define S4(...) S(S(S(S(__VA_ARGS__))))
#define R16(...) R4(R4(R4(R4(__VA_ARGS__))))
#define B16(...) B4(B4(B4(B4(__VA_ARGS__))))
#define E16(...) E4(E4(E4(E4(__VA_ARGS__))))
#define S16(...) S4(S4(S4(S4(__VA_ARGS__))))
#define TO63(M16, M4, M, ...) M16(M16(M16(M4(M4(M4(M(M(M(__VA_ARGS__)))))))))

typedef TO63(R16, R4, R, int) Deep;
#define ONE [1]
#define ONE4 ONE ONE ONE ONE
#define ONE16 ONE4 ONE4 ONE4 ONE4
#define OPEN4 {{{{
#define CLOSE4 }}}}
#define OPEN16 OPEN4 OPEN4 OPEN4 OPEN4
#define CLOSE16 CLOSE4 CLOSE4 CLOSE4 CLOSE4
#define ONE64 ONE16 ONE16 ONE16 ONE16
#define OPEN64 OPEN16 OPEN16 OPEN16 OPEN16
#define CLOSE64 CLOSE16 CLOSE16 CLOSE16 CLOSE16
#define ONE256 ONE64 ONE64 ONE64 ONE64
#define OPEN256 OPEN64 OPEN64 OPEN64 OPEN64
#define CLOSE256 CLOSE64 CLOSE64 CLOSE64 CLOSE64

static Deep braced = TO63(B16, B4, B, 7);
static Deep elided = {TO63(E16, E4, E, 7)};
static Deep designated = {TO63(S16, S4, S, ) = 7, .b = 5};
static int cube ONE256 = OPEN256 9 CLOSE256;

/* the members after a brace go on from the member that the brace was for */
struct Mid { int a; struct { int b[2], c; } m[2]; int d, e; };
static struct Mid middle = {1, {{{2, 3}, 4}, {{5}, 6}}, 7, 8};

static int sum(const void *p) {
    int v[64], n = 0;
    memcpy(v, p, sizeof v);
    for (int i = 0; i < 64; i++) n += v[i] * (i + 1);
    return n;
}

int main(void) {
    int n = 0;
    TO127(FOR16, FOR4, FOR, n++;)
    printf("for %d\n", n);
    n = 0;
    TO127(WHILE16, WHILE4, WHILE, n++;)
    printf("while %d\n", n);
    n = 0;
    TO127(DO16, DO4, DO, n++;)
    printf("do %d\n", n);
    n = 0;
    TO127(SWITCH16, SWITCH4, SWITCH, n++;)
    printf("switch %d\n", n);
    n = 0;
    MIX4(MIX4(MIX4(MIX4(MIX4(MIX4(MIX4(MIX4(n++;))))))))
    printf("mix %d\n", n);

    Deep a = TO63(B16, B4, B, 7), b = {TO63(E16, E4, E, 7)}, c = {TO63(S16, S4, S, ) = 7, .b = 5};
#if defined(__clang__) /* clang stops at 256 and counts the braces of main too */
    int local[1] = {8};
#else
    int local ONE256 = OPEN256 8 CLOSE256;
#endif
    printf("records %d %d %d %d\n", (int)sizeof(Deep), sum(&braced), sum(&elided), sum(&designated));
    printf("records %d %d %d\n", sum(&a), sum(&b), sum(&c));
    struct Mid mid = {1, {{{2, 3}, 4}, {{5}, 6}}, 7, 8};
    int v[2][9];
    memcpy(v[0], &middle, sizeof v[0]);
    memcpy(v[1], &mid, sizeof v[1]);
    for (int i = 0; i < 18; i++) printf("%d%c", v[i / 9][i % 9], i % 9 == 8 ? '\n' : ' ');
    printf("arrays %d %d\n", *(int *)cube, *(int *)local);
    return 0;
}
