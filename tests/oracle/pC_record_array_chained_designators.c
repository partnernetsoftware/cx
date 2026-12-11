// covers: C99-6.7.8
#include <stdio.h>

struct Leaf { int a; int b; };
struct Node { int x; struct Leaf leaf; int cells[3]; };
struct Tile { int cells[2][3]; int tail; };
static struct Tile tiles[3] = { [2].cells[1][1] = 40, 41, 42, [0].cells[0][2] = 43 };
static struct Node files[4] = {
    [2] = { .x = 6 }, [2].leaf.b = 7, 8, [0].cells[1] = 10, 11, [3].x = -1
};
static struct Node globals[3] = { [1].x = 12, [1] = { .leaf.a = 13, 14, 15 } };

static void show(struct Node *p) {
    printf("%d %d %d %d %d %d\n", p->x, p->leaf.a, p->leaf.b,
           p->cells[0], p->cells[1], p->cells[2]);
}

int main(void) {
    static struct Node saved[4] = { [0].x = 1, [3].cells[2] = 24, [1].leaf.a = 25, 26 };
    int v = 27, w = 30;
    struct Node automatic[4] = { [2].leaf.b = v++, 28, [1].cells[1] = w++, 29 };
    show(&files[0]); show(&files[1]); show(&files[2]); show(&files[3]);
    show(&globals[1]); show(&saved[0]); show(&saved[1]); show(&saved[3]);
    show(&automatic[0]); show(&automatic[1]); show(&automatic[2]);
    printf("%d %d\n", v, w);
    printf("%d %d %d %d %d %d\n", tiles[0].cells[0][2], tiles[2].cells[0][2],
           tiles[2].cells[1][0], tiles[2].cells[1][1], tiles[2].cells[1][2], tiles[2].tail);
    return 0;
}
