#include <stdio.h>

typedef struct { short key; char mark; } Pair;
struct Record { int count; Pair items[3]; int grid[2][2]; char name[4]; };

int main(void) {
    Pair pairs[3] = {{11, 'a'}, {22}};
    struct Record r = {
        .items = {{1, 'x'}, {2, 'y'}},
        .grid = {{3}, {4, 5}},
        .name = "ok",
        .count = 6
    };
    struct Record flat = {7, 8, 'z', 9, 'w', 10, 'v', 11, 12, 13, 14, "end"};
    printf("%zu %d %c %d %d %d\n", sizeof(Pair), pairs[0].key, pairs[0].mark,
           pairs[1].key, pairs[1].mark, pairs[2].key);
    printf("%d %d %c %d %d %d %s\n", r.count, r.items[1].key, r.items[1].mark,
           r.items[2].key, r.grid[0][1], r.grid[1][1], r.name);
    printf("%d %d %c %d %s\n", flat.count, flat.items[2].key, flat.items[1].mark,
           flat.grid[1][0], flat.name);
    return 0;
}
