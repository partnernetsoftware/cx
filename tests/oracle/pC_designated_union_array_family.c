#include <stdio.h>

struct Pair { short x, y; };
union Item { int a[3]; unsigned tag; struct Pair p; };

union Item fixed[4] = {
    [0].a[1] = 11, 13,
    [1].tag = 17u,
    [2].p.x = 19, 23,
    [3].a[0] = 29,
    [3].a[2] = 43
};

static union Item sparse[] = {
    [4].a[0] = 47, 53, 59, 65,
    [1].tag = 61u
};

union Text { char bytes[4]; unsigned tag; };
static union Text text[] = { [2] = { .bytes = "x," }, [0].tag = 79u };

int main(void) {
    union Item local[2] = { [0].a[1] = 67, 71, [1].tag = 73u };
    union Item *p = fixed;
    printf("%d %d %d %u %d %d %d %d %d\n", p->a[0], p->a[1], p->a[2],
           p[1].tag, p[2].p.x, p[2].p.y, p[3].a[0], p[3].a[1], p[3].a[2]);
    printf("%zu %u %d %d %d %d %d %d %u\n", sizeof sparse / sizeof sparse[0],
           sparse[1].tag, sparse[4].a[0], sparse[4].a[1], sparse[4].a[2], sparse[5].a[0],
           local[0].a[1], local[0].a[2], local[1].tag);
    printf("%zu %u %d %d %d\n", sizeof text / sizeof text[0], text[0].tag,
           text[2].bytes[0] == 'x', text[2].bytes[1] == ',', text[2].bytes[2]);
    return 0;
}
