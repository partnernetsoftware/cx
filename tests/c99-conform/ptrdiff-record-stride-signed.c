// covers: C99-6.5.6 C99-7.17
#include <stddef.h>
#include <stdio.h>

struct Entry { int key; char text[5]; };
static struct Entry rows[4] = { {1, "abc"}, {2, "bcd"}, {4, "cde"}, {8, "def"} };
static ptrdiff_t gap(struct Entry *from, struct Entry *to) { return to - from; }

int main(void) {
    struct Entry *mid = rows + 2;
    struct Entry *end = rows + 4;
    ptrdiff_t a = gap(mid, end);
    ptrdiff_t b = gap(end, rows + 1);
    printf("%td %td %d %d\n", a, b, (end + b)->key, mid[-1].text[0]);
    return 0;
}
