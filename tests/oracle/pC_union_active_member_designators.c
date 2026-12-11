// covers: C99-6.7.8 6.5.2.3
#include <stdio.h>

struct Left { int tag; unsigned short count; int tail[2]; };
struct Right { int code; unsigned short n; double reading; };
union Cell { struct Left left; struct Right right; int integer; };
struct Row { union Cell cells[3]; };

int main(void) {
    union Cell u = { .left = {3, 4, {8, 9}}, .right.reading = 2.5, .right.n = 11 };
    struct Row table = { .cells[0].left.tail[1] = 17, .cells[1].right = {19, 23, 4.5},
                         .cells[0].left.tag = 29, .cells[2].integer = 31 };
    union Cell *p = &u;
    printf("%d %u %d\n", p->left.tag, (unsigned)p->left.count, p->right.reading == 2.5);
    printf("%d %d %d %u %d %d\n", table.cells[0].left.tag, table.cells[0].left.tail[1],
           table.cells[1].left.tag, (unsigned)table.cells[1].left.count,
           table.cells[1].right.reading == 4.5, table.cells[2].integer);
    return 0;
}
