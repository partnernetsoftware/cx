/* A constant expression in a declaration, an initializer or offsetof may define records of its own (C99 6.7.2.3p5):
 * the table of records grows while the outer record is being laid out or read. */
#include <stddef.h>
#include <stdio.h>

#define NEW(n) sizeof(struct { char bytes[n]; })
#define FIVE NEW(1) + NEW(1) + NEW(1) + NEW(1) + NEW(1)

/* bit-field widths: 21 records each */
#define FIELDS(n)                                                                 \
    struct fields##n { char lead; unsigned a : FIVE; unsigned b : FIVE + 6;       \
                       unsigned c : FIVE; unsigned long long d : FIVE + 31; };    \
    static struct fields##n fields##n = { 1, 17, 1025, 30, 0x700000001 };
#define CHECK_FIELDS(n)                                                                             \
    if (sizeof(struct fields##n) != 16 || fields##n.a != 17 || fields##n.b != 1025 ||               \
        fields##n.c != 30 || fields##n.d != 0x700000001) wrong++;

/* a file-scope union with its array: 21 records each */
#define UNIONS(n) static union cell##n { int whole; char part[4]; } row##n[FIVE + FIVE + FIVE + FIVE];
#define CHECK_UNIONS(n) \
    row##n[19].part[0] = 3; \
    if (sizeof row##n != 80 || row##n[19].whole != 3 || row##n[18].whole) wrong++;

struct inner { short lead; int cell[8][8]; };
struct outer { char lead; struct inner list[8]; };
/* offsetof with constant indexes: 15 records each */
#define OFFSET(n) \
    if (offsetof(struct outer, list[FIVE].cell[FIVE][FIVE]) != 4 + 5 * 260 + 4 + 5 * 32 + 5 * 4) wrong++;

/* static and local objects with a new structure in every value: 24 and 24 records each */
struct pair { long a, b; int d[2]; struct { short x, y; } e; unsigned bits : 5; long last; };
#define VALUES { NEW(1), NEW(2), { NEW(3), NEW(1) }, { NEW(5), NEW(6) }, NEW(1), NEW(8) }
static int check(const struct pair *p) {
    return p->a != 1 || p->b != 2 || p->d[0] != 3 || p->d[1] != 1 || p->e.x != 5 || p->e.y != 6 ||
           p->bits != 1 || p->last != 8;
}
#define OBJECTS(n) static struct pair object##n = VALUES; static struct pair list##n[2] = { VALUES, VALUES };
#define CHECK_OBJECTS(n) { struct pair v = VALUES, w[2] = { VALUES, VALUES };                        \
                           wrong += check(&object##n) + check(&list##n[0]) + check(&list##n[1]);     \
                           wrong += check(&v) + check(&w[0]) + check(&w[1]); }

#define TEN(m, n) m(n##0) m(n##1) m(n##2) m(n##3) m(n##4) m(n##5) m(n##6) m(n##7) m(n##8) m(n##9)

TEN(FIELDS, 1) TEN(FIELDS, 2) TEN(FIELDS, 3)
TEN(UNIONS, 1) TEN(UNIONS, 2) TEN(UNIONS, 3)
TEN(OBJECTS, 1) TEN(OBJECTS, 2) TEN(OBJECTS, 3)

int main(void) {
    int wrong = 0;
    TEN(CHECK_FIELDS, 1) TEN(CHECK_FIELDS, 2) TEN(CHECK_FIELDS, 3)
    TEN(CHECK_UNIONS, 1) TEN(CHECK_UNIONS, 2) TEN(CHECK_UNIONS, 3)
    TEN(CHECK_OBJECTS, 1) TEN(CHECK_OBJECTS, 2) TEN(CHECK_OBJECTS, 3)
    TEN(OFFSET, 1) TEN(OFFSET, 2) TEN(OFFSET, 3) TEN(OFFSET, 4) TEN(OFFSET, 5) TEN(OFFSET, 6)
    printf("%d %d\n", wrong, (int)sizeof(struct outer));
    return wrong != 0;
}
