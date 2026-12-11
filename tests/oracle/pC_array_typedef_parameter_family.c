// covers: C99-6.5.6
#include <stdio.h>

typedef short Row[3];
typedef short Plane[2][3];
typedef Plane *PlanePtr;
typedef Row *RowPtr;
typedef RowPtr RowAlias;

static int effects;
static int index_once(void) { return ++effects; }

static RowAlias next_row(RowAlias p) { return p + 1; }
static PlanePtr next_plane(PlanePtr p) { return p + 1; }

static int adjusted(Plane p, Row q) {
    return (*(p + 1))[2] * 10 + q[1];
}

int main(void) {
    short a[2][2][3] = {{{1, 2, 3}, {4, 5, 6}}, {{7, 8, 9}, {10, 11, 12}}};
    Plane *p = a;
    PlanePtr b = next_plane(p);
    RowAlias r = next_row((*b));
    (*r)[2] += 3;
    int full = (int)sizeof *b;
    int row = (int)sizeof ((*b)[index_once()]);
    int elem = (int)sizeof (*b)[index_once()][2];
    printf("%d %d %d %d %d %d %d\n", adjusted(*p, (*b)[0]), b[0][1][2],
           (int)(b - p), full, row, elem, effects);
    return 0;
}
