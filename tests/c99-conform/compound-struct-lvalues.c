// covers: C99-6.5.2.5
#include <stdio.h>
struct Cell { int x; int y; };
typedef struct Cell Cell;
int main(void) {
    Cell *a = &(Cell){.y = 5};
    struct Cell *b = &(struct Cell){8, 9};
    a->x = 3;
    printf("%d %d %d %d\n", a->x, a->y, b->x, (struct Cell){4, 7}.y);
    return 0;
}
