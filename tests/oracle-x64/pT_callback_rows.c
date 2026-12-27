// covers: C99-6.5.6 C99-6.5.3
/* A row of pointers to functions is a row like any other: a pointer to it steps over all of it, wherever the table, the
 * member, the parameter or the pointer is declared, and __typeof__ and _Generic see its type. */
#include <stdio.h>

typedef int (*PF)(int);
typedef int F(int);
typedef struct { int x, y; } A;
typedef int I;
typedef int *IP;
typedef struct Q Q;

#define AT(p, q) (int)(((char *)(p) - (char *)(q)) / (int)sizeof(void *))
#define SLOTS(n) (int)(sizeof(n) / sizeof(void *))

static int up(int x) { return x + 1; }
static int twice(int x) { return x * 2; }

struct holder { PF (*rows)[2]; PF own[2][2]; F *(*plain)[2]; };

static PF grid[3][2] = {{up, twice}, {twice, up}, {up, up}};
static PF pair[2] = {twice, up};
static PF deep[2][3][2];
extern PF later[2];
extern A *records[2];
static PF inner_first[2] = {up, twice};

static int parameter(PF (*p)[2], int i, int j, int x) { return p[i][j](x) * 10 + AT(p + 1, p); }
static int adjusted(PF p[][2], int x) { p++; return (*p)[0](x) * 10 + SLOTS(*p); }

static void tables(void) {
    struct holder h = {grid, {{up, twice}, {twice, up}}, grid};
    PF (*row)[2] = grid;
    printf("%d %d %d %d\n", AT(grid + 1, grid), AT(&grid[1] + 1, grid), AT(deep[1] + 1, deep), AT(&grid + 1, grid));
    printf("%d %d %d\n", h.rows[1][0](5), AT(h.rows + 1, h.rows), SLOTS(*h.rows));
    printf("%d %d %d %d\n", AT(h.own + 1, h.own), h.own[1][0](7), AT(h.plain + 1, h.plain), h.plain[2][1](7));
    printf("%d %d\n", parameter(grid, 1, 0, 4), adjusted(grid, 4));
    row++;
    printf("%d %d %d\n", (*row)[0](9), AT(row, grid), (int)(&grid[2] - &grid[0]));
}

static void addresses(void) {
    extern PF later[2];
    extern A *records[];
    static void *second = &inner_first[1];
    A *const none[2] = {0};
    printf("%d %d %d %d\n", AT(&pair + 1, pair), AT(&later + 1, later), AT(1 + &records, records), AT(&none + 1, none));
    printf("%d %d %d %d\n", SLOTS(*&later), SLOTS(*&records), (*&pair)[1](3), (&pair)[0][0](3));
    {
        extern PF inner_first[2];
        static void *again = &inner_first[1];
        printf("%d %d\n", AT(second, inner_first), again == second);
    }
}

static void types(void) {
    static __typeof__(&pair) kept = &pair;
    __typeof__(&pair) p = &pair;
    __typeof__(grid + 1) q = grid;
    __typeof__(grid[0]) copy = {up, up};
    __typeof__(grid) all;
    __typeof__(later) known;
    q++;
    printf("%d %d %d %d\n", (*p)[0](8), AT(p + 1, p), (*q)[0](3), AT(q, grid));
    printf("%d %d %d %d %d\n", (*kept)[1](3), copy[1](1), SLOTS(copy), SLOTS(all), SLOTS(known));
    printf("%d %d %d\n", _Generic(&pair, PF (*)[2]: 1, default: 0), _Generic(&pair, PF (*)[3]: 1, default: 0),
           _Generic(&pair, PF *: 1, default: 0));
    printf("%d %d\n", _Generic(grid, PF (*)[2]: 1, default: 0), _Generic(*q, PF *: 1, default: 0));
}

static I *numbers[2];
static IP *places[2];
static Q *hidden[2];
static void scalar_typedefs(void) {
    int cells[3] = {1, 2, 3}, *cell = cells;
    numbers[0] = cells;
    numbers[1] = cells + 1;
    places[0] = &cell;
    printf("%d %d %d\n", AT(numbers + 1, numbers), AT(&numbers + 1, numbers), AT(&hidden + 1, hidden));
    printf("%d %d %d\n", *(numbers[0] + 1), numbers[1][1], **places[0]);
    ++*numbers[1];
    ++numbers[0];
    printf("%d %d\n", *numbers[0], (int)(&numbers[1] - numbers));
    printf("%d %d\n", _Generic(&numbers[0], I **: 1, default: 0), _Generic(places[0], int **: 1, default: 0));
}

int main(void) {
    tables();
    addresses();
    types();
    scalar_typedefs();
    return 0;
}

PF later[2] = {up, twice};
A *records[2];
