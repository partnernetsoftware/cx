/* A tag that a member of a file-scope record names first is declared there; its record may be completed later. */
#include <stdio.h>

struct Set { struct Item *first; union Word *word; int n; };
struct Item { int x, y; struct Item *next; };
union Word { int i; unsigned char b[4]; };

static int sum(const struct Set *s) {
    int t = 0;
    for (const struct Item *p = s->first; p; p = p->next) t += p->x * p->y;
    return t + s->word->b[0];
}

int main(void) {
    struct Item b = {5, 6, 0}, a = {3, 4, &b};
    union Word w = {7};
    struct Set s;
    s.first = &a; s.word = &w; s.n = 2;
    printf("%d %d %d\n", sum(&s), s.first->next->y, s.word->i);
    return 0;
}
