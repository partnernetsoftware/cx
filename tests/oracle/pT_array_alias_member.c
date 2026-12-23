/* A member declared with an array alias, R3 *p with typedef int R3[3], is int (*p)[3]: p + 1 moves a whole row and
 * *p is the row. The same for a two-dimensional alias, an alias of the pointer, a promoted member and a union. */
#include <stdio.h>

typedef int R3[3];
typedef R3 *RP;
typedef short G23[2][3];
typedef double D2[2];

struct S {
    char tag;
    R3 *p;
    const R3 *c;
    RP q;
    G23 *g;
    D2 *d;
    R3 own;
    R3 *pair[2];
    struct { R3 *in; };
};
union U { R3 *p; long long v; };

static int rows[4][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
static short grid[2][2][3];
static double reals[3][2];
static struct S whole;

static int sum(const struct S *s, int n) {
    int total = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < 3; j++) total = total * 3 + s->p[i][j];
    return total;
}

int main(void) {
    struct S s = {0}, *z = &s;
    s.p = rows;
    s.c = (const R3 *)rows;
    s.q = rows + 1;
    s.g = grid;
    for (int i = 0; i < 6; i++) reals[i / 2][i % 2] = i + 0.5;
    for (int i = 0; i < 12; i++) grid[i / 6][i / 3 % 2][i % 3] = (short)(i + 1);
    s.d = reals;
    s.pair[0] = rows;
    s.pair[1] = rows + 2;
    s.in = rows;
    printf("%d %d %d ", s.p + 1 == &rows[1], z->p + 2 == &rows[2], 3 + z->p == &rows[3]);
    printf("%d %d %d\n", (*s.p)[1], z->p[1][2], (*(s.p + 2))[0]);
    printf("%d %d ", s.c[3][1], (*(z->c + 1))[1]);
    printf("%d %d ", s.q + 1 == &rows[2], z->q[1][0]);
    printf("%d %d %d\n", s.g + 1 == &grid[1], z->g[1][1][2], (*s.g)[1][0]);
    printf("%g %g ", z->d[2][1], (*(s.d + 1))[0]);
    printf("%d %d %d\n", s.pair[1] + 1 == &rows[3], z->pair[1][1][2], s.in[1][1]);
    printf("%d %d %d ", (int)(sizeof *s.p / sizeof(int)), (int)(sizeof *z->g / sizeof(short)), (int)sizeof s.p[0][0]);
    printf("%d\n", (int)(sizeof s.own / sizeof(int)));

    s.p++;
    printf("%d ", s.p == &rows[1]);
    ++z->p;
    s.p += 1;
    printf("%d ", s.p == &rows[3]);
    printf("%d ", (int)(s.p - rows));
    R3 *old = z->p--;
    printf("%d %d ", old == &rows[3], s.p == &rows[2]);
    s.p -= 2;
    printf("%d\n", sum(&s, 4));

    (*s.p)[1] = 77;
    z->p[2][0] = 78;
    s.p[1][2] += 5;
    printf("%d %d %d %d %d\n", rows[0][0], rows[0][1], rows[0][2], rows[1][2], rows[2][0]);
    whole.p = rows + 1;
    union U u;
    u.p = whole.p + 1;
    printf("%d %d %d\n", whole.p[1][1], u.p == &rows[2], u.p[1][0]);
    return 0;
}
