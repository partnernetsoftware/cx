#include <stddef.h>
#include <stdio.h>

typedef short Row[5];
static Row grid[3] = {{1, 2}, {3, 4, 5}, {6, 7, 8, 9, 10}};
static Row zero_grid[2];
struct Entry { int key; char name[5]; };
static struct Entry entries[4] = {{1, "a"}, {2, "b"}, {4, "c"}, {8, "d"}};

static ptrdiff_t row_gap(Row *a, Row *b) { return a - b; }
static ptrdiff_t entry_gap(struct Entry *a, struct Entry *b) { return a - b; }
static int entry_before(struct Entry *a, struct Entry *b) { return a - b < 0u; }

int main(void) {
    Row local[2] = {{12}, {13, 14}};
    Row *p = grid + 2;
    Row *end = grid + 3;
    ptrdiff_t back = row_gap(grid, p);
    struct Entry *e = entries + 4;
    ptrdiff_t prev = entry_gap(entries + 1, e);
    char *name = entries[1].name;
    long words[4] = {10, 20, 30, 40};
    long *q = words + 4;
    zero_grid[1][4] = 19;
    printf("%td %td %td %td %d %d %d\n", back, end - grid, p - p,
           row_gap(local + 2, local), (*(p + back))[1], p[-1][2], zero_grid[1][4]);
    printf("%td %td %td %d %d %d %td %td\n", prev, entry_gap(e, entries),
           entry_gap(e, e), (e + prev)->key, (e + prev)->name[0],
           entry_before(entries + 1, e), name - (name + 4), words - q);
    return 0;
}
