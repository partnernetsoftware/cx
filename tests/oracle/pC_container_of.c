/* container_of: recover the enclosing record from a member pointer with offsetof. */
#include <stdio.h>
#include <stddef.h>
struct Link { struct Link *next; };
struct Item { int id; double weight; struct Link link; char name[8]; };
#define container_of(p, T, m) ((T *)((char *)(p) - offsetof(T, m)))
int main(void) {
    struct Item items[3] = {{1, 0.5, {0}, "one"}, {2, 1.5, {0}, "two"}, {3, 2.5, {0}, "three"}};
    items[0].link.next = &items[1].link;
    items[1].link.next = &items[2].link;
    int ids = 0; double w = 0;
    for (struct Link *l = &items[0].link; l; l = l->next) {
        struct Item *it = container_of(l, struct Item, link);
        ids = ids * 10 + it->id;
        w += it->weight;
    }
    struct Item *last = container_of(items[1].link.next, struct Item, link);
    printf("%d %.1f %s %d\n", ids, w, last->name, (int)offsetof(struct Item, link));
    return 0;
}
