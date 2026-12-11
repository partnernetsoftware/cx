// covers: C99-6.5.16 6.5.2.3
#include <stdio.h>

struct Pair { int x, y; };
struct Container { struct Pair pair; int marker; };
static struct Container make(int base) {
    struct Container result = {{base, base + 5}, 87};
    return result;
}

int main(void) {
    struct Container first = {{1, 2}, 19};
    struct Container second = {{3, 4}, 23};
    struct Container *p = &first;
    p->pair = second.pair = make(7).pair;
    second.pair.y = 41;
    printf("%d %d %d %d %d\n", first.pair.x, first.pair.y, second.pair.y,
           first.marker, second.marker);
    return 0;
}
