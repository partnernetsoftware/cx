// covers: C99-6.7.8
#include <stdio.h>

struct Pair { int x, y; };
union Item { int scalar; struct Pair pair; };
struct Box { union Item value; int tail[5]; };

int main(void) {
    struct Box b = { .value.pair = {8, 9}, .value.scalar = 3, .value.pair.y = 7,
                     .tail = {[3] = 5, [1] = 4, [3] = 11} };
    printf("%d %d %d %d %d %d %d\n", b.value.pair.x, b.value.pair.y,
           b.tail[0], b.tail[1], b.tail[2], b.tail[3], b.tail[4]);
    return 0;
}
