// covers: C99-6.7.8
#include <stdio.h>

struct Pair { int x, y; };
union Cell { int number; struct Pair pair; };
struct Entry { union Cell cell; int mark; };

int main(void) {
    struct Entry items[4] = {
        [1].cell.pair.x = 3, 5, 7,
        [2].cell.pair.y = 11, 13,
        [1].cell.pair.y = 17,
        [3].cell.number = 19, 23,
    };
    printf("%d %d %d %d %d %d %d %d %d\n", items[0].mark,
           items[1].cell.pair.x, items[1].cell.pair.y, items[1].mark,
           items[2].cell.pair.x, items[2].cell.pair.y, items[2].mark,
           items[3].cell.number, items[3].mark);
    return 0;
}
