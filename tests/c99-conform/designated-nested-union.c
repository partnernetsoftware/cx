// covers: C99-6.7.8
#include <stdio.h>
struct Pair { int x, y; };
union Cell { long scalar; struct Pair pair; };
struct Record { union Cell cell; int tail[4]; };
int main(void) {
    struct Record r = {.cell.pair.y = 7, .cell.pair.x = 3, .tail[2] = 9, 12};
    printf("%d %d %d %d %d %d\n", r.cell.pair.x, r.cell.pair.y,
           r.tail[0], r.tail[1], r.tail[2], r.tail[3]);
    return 0;
}
