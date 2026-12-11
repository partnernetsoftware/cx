// covers: C99-6.5.16 C99-6.5.6
#include <stdio.h>

struct Cursors { int *inside; int *other; };
static int picks;
static struct Cursors *locate(struct Cursors *c) { ++picks; return c; }

int main(void) {
    int a[4] = {3, 9, 27, 81};
    struct Cursors c = {a, a + 3};
    int first = *(locate(&c)->inside += 2);
    int last = *(locate(&c)->other -= 2);
    printf("%d %d %d %d %d\n", first, last, *c.inside, *c.other, picks);
    return 0;
}
