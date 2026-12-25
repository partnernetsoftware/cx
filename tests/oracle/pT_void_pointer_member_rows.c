// covers: C99-6.7.5.2 C99-6.5.3.4
#include <stdio.h>

/* A member table of void pointers with more than one dimension: the size of
   the record and of a row, the place of the next member, and the elements. */
struct Box { char tag; void *slot[2][3]; int after; };
static int cells[2] = {5, 9};
static void *table[2][2];

int main(void) {
    struct Box *p = 0;
    void *(*row)[3];
    printf("%d %d\n", (int)sizeof(struct Box), (int)sizeof p->slot);
    printf("%d %d\n", (int)(sizeof p->slot / sizeof p->slot[0]), (int)sizeof *row);
    struct Box box;
    box.after = 42;
    box.slot[0][0] = &cells[0];
    box.slot[1][2] = &cells[1];
    printf("%d %d %d\n", *(int *)box.slot[0][0], *(int *)box.slot[1][2], box.after);
    static void *kept[2][2];
    table[1][0] = &cells[0];
    kept[1][0] = &cells[1];
    printf("%d %d %d\n", *(int *)table[1][0], *(int *)kept[1][0], (int)sizeof table);
    return 0;
}
