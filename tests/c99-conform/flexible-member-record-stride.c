// covers: C99-6.7.2.1
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct Item { int number; unsigned char mark; };
struct Bag { char id; struct Item items[]; };

int main(void) {
    struct Bag *a = malloc(sizeof *a + 2 * sizeof a->items[0]);
    struct Bag *b = malloc(sizeof *b + sizeof b->items[0]);
    if (!a || !b) { free(a); free(b); return 2; }
    a->id = 'a';
    b->id = 'b';
    a->items[0] = (struct Item){ 31, 2 };
    a->items[1] = (struct Item){ 47, 3 };
    b->items[0] = (struct Item){ 59, 5 };
    printf("%c%c %zu %zu %d %d %d %d\n", a->id, b->id, offsetof(struct Bag, items),
           sizeof a->items[0], a->items[0].number, a->items[1].number,
           b->items[0].number, (int)a->items[1].mark + b->items[0].mark);
    free(b);
    free(a);
    return 0;
}
