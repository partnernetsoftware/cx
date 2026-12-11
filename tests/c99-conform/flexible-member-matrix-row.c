// covers: C99-6.7.2.1
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct Tile { char tag; short row[][3]; };

int main(void) {
    struct Tile *p = malloc(sizeof *p + 2 * sizeof p->row[0]);
    if (!p) return 2;
    p->tag = 'Q';
    p->row[0][2] = 29;
    p->row[1][0] = -31;
    p->row[1][2] = 37;
    printf("%c %zu %zu %zu %d %d %d\n", p->tag, offsetof(struct Tile, row),
           sizeof *p, sizeof p->row[0], p->row[0][2], p->row[1][0], p->row[1][2]);
    free(p);
    return 0;
}
