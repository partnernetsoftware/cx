// covers: C99-6.5.2.3
#include <stdio.h>
struct Cell { int v; };
struct Box { struct Cell cells[2]; };
struct Link { struct Box *box; };
int main(void) {
    struct Box b = {{{7}, {11}}};
    struct Link l = {&b};
    struct Link *p = &l;
    int *q = &p->box->cells[1].v;
    *q = p->box->cells[0].v + 5;
    printf("%d %d %d\n", b.cells[0].v, b.cells[1].v, q == &b.cells[1].v);
    return 0;
}
