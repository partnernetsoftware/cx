/* A typedef that completes a tag of the file declares its own name. */
#include <stdio.h>

typedef int Count;
struct Pair { int a; short b; };
struct Node;
static Count between(Count a) { return a + 1; }
typedef struct Node { struct Pair pair; int value; } Item;
static Item items[3] = {{{1, 2}, 3}, {{4, 5}, 6}, {{7, 8}, 9}};

static int sum(const Item *p, int n) { int t = 0; while (n--) t += p[n].pair.a * p[n].value; return t; }

int main(void) {
    Item copy = items[1];
    printf("%d %d %d\n", sum(items, 3), between(copy.pair.b), (int)sizeof(Item));
    return 0;
}
