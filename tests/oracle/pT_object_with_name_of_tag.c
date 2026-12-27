/* An object, a function or a constant hides no tag and is hidden by none (C99 6.2.3p1): sizeof(name) is its own size. */
#include <stdio.h>
struct list { int x, y, z; } list[3];
struct node { int x, y; };
struct node *node;
struct mark { int x, y; };
static char mark = 5;
union cell { char text[3]; };
int cell[4];
char room[sizeof(cell)];
struct step { int x, y; };
enum { step = 7 };
struct made { int x, y; };
static struct made made(struct made a) { a.x++; return a; }
static int sum(struct list a, const struct node *b) { return a.x + b->y; }
typedef struct both { int x; } both;
struct later { int x, y, z; };
typedef struct later later;
char inner;
int main(void) {
    struct list a = {1, 2, 3};
    struct made m = {4, 5};
    int words[4] = {4, 5, 6, 7};
    node = &(struct node){8, 9};
    printf("%d %d %d\n", (int)sizeof(list), (int)(sizeof(list) / sizeof(list[0])), (int)sizeof(struct list));
    printf("%d %d %d\n", (int)sizeof(node) == (int)sizeof(void *), (int)sizeof(*node), (int)sizeof(node->x));
    printf("%d %d %d\n", (int)sizeof(mark), (mark)-2, (int)sizeof(struct mark));
    printf("%d %d %d\n", (int)sizeof(cell), (int)sizeof room, (int)sizeof(union cell));
    printf("%d %d %d\n", (int)sizeof(step), (step)-2, (int)sizeof(struct step));
    printf("%d %d %d\n", made(m).x, sum(a, node), (int)sizeof(struct made));
    printf("%d %d\n", (int)sizeof(both), (int)sizeof(later));
    for (struct node k = {0, 1}; k.x < 2; k.x++) printf("%d ", k.y);
    ((struct node *)words)->y = 8;
    ((struct node *)words)[1].x = 9;
    printf("%d %d\n", words[1], words[2]);
    {
        struct inner { int x, y; };
        struct inner k = {1, 2};
        both b = {3};
        later c = {4, 5, 6};
        printf("%d %d %d %d\n", (int)sizeof(inner), (int)sizeof(k), b.x, c.z);
    }
    return 0;
}
