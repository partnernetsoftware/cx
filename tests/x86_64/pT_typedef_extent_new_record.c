/* The extent of a file-scope array typedef may define a record (C99 6.7.2.3p5, 6.6p8).  The typedef keeps its own
 * element type, extents and name. */
#include <stdio.h>
#if defined(__clang__)
#pragma clang diagnostic ignored "-Wtypedef-redefinition" /* plain is declared twice */
#endif

struct pair { short a, b; };
typedef int plain[sizeof(struct { char bytes[5]; })];
typedef short nested[2][sizeof(struct { int x, y; })];
typedef unsigned char bytes[(int)sizeof(struct { short s[3]; })][3];
typedef struct pair records[sizeof(struct { char bytes[3]; })];
typedef nested cube[sizeof(struct { char bytes[4]; })];
typedef int plain[sizeof(struct { char bytes[5]; })];
typedef long after;

/* 1330 records: the table grows while an extent is read */
#define NEW(n) sizeof(struct { char bytes[n]; })
#define FIVE NEW(1) + NEW(1) + NEW(1) + NEW(1) + NEW(1)
#define TEN(m, n) m(n##0) m(n##1) m(n##2) m(n##3) m(n##4) m(n##5) m(n##6) m(n##7) m(n##8) m(n##9)
#define EXTENTS(n) typedef short extent##n[FIVE][FIVE + NEW(1)][FIVE + NEW(2)];
#define CHECK(n) { static extent##n v; if (sizeof(extent##n) != 5 * 6 * 7 * 2 || (char *)&v[1][1][1] - (char *)v != 100) wrong++; }
TEN(EXTENTS, 1) TEN(EXTENTS, 2) TEN(EXTENTS, 3) TEN(EXTENTS, 4) TEN(EXTENTS, 5) TEN(EXTENTS, 6) TEN(EXTENTS, 7)

static plain numbers = { 1, 2, 3, 4, 5 };
static cube grid;
static records list = { { 1, 2 }, { 3, 4 }, { 5, 6 } };

int main(void) {
    plain local = { 10, 20 };
    bytes block;
    grid[3][1][7] = 9;
    block[5][2] = 11;
    printf("%d %d %d %d\n", (int)sizeof(plain), (int)sizeof(nested), (int)sizeof(bytes), (int)sizeof(records));
    printf("%d %d %d\n", (int)sizeof(cube), (int)sizeof(numbers), (int)sizeof(after));
    printf("%d %d %d %d\n", numbers[4], local[1] + local[4], list[2].b, grid[3][1][7]);
    int wrong = 0;
    TEN(CHECK, 1) TEN(CHECK, 2) TEN(CHECK, 3) TEN(CHECK, 4) TEN(CHECK, 5) TEN(CHECK, 6) TEN(CHECK, 7)
    printf("%d %d\n", block[5][2], wrong);
    return wrong;
}
