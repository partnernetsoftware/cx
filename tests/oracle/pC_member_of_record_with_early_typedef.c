// covers: C99-6.7.2.1
/* A typedef may name a structure or union before its members are known. A record that has it as a member has the
 * size, the alignment and the offsets of the complete type, wherever the typedef stands. */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Point { long long x, y; };
typedef struct Point Point;
typedef struct Point *PointRef;
typedef Point Pair[2];
typedef struct { Point at; int id; } Node;
typedef struct { char c; struct Point at[2]; int id; } Row;
typedef struct Tree { struct Tree *left, *right; Point at; int id; } Tree;
typedef struct Deep { struct Inner { char c; Point at; int id; } in, *to; struct Inner more[2]; int id; } Deep;
typedef struct { char c; struct { Point at; int depth; }; union { Point other; char text[3]; } u; int id; } Mixed;
typedef union { Point at; char text[3]; int id; } Either;
typedef struct { Point *at, *many[3]; int (*measure)(Point); PointRef ref; int id; } Pointers;
typedef struct { Pair two; int id; } Paired;

typedef union Cell Cell;
union Cell { double d; char raw[20]; };
typedef struct { char c; Cell cell; int id; } Board;

typedef struct Late Late;
static int late_id(const Late *v);
struct Late { Point at; Node node; int id; };
typedef struct { Late late; int id; } Keeper;

typedef char NodeBytes[sizeof(Node)];
static Node make_node(int id);
static int node_id(Node v);
static Node file_nodes[3] = {{{1, 2}, 3}, {{4, 5}, 6}};
static char file_bytes[sizeof(Row) + 1];

static Node make_node(int id) { Node v = {{10, 20}, id}; return v; }
static int node_id(Node v) { v.at.x = 0; return v.id + (int)v.at.y; }
static int late_id(const Late *v) { return v->id * 10 + v->node.id; }

static int in_block(void) {
    typedef struct Point Spot;
    typedef struct { Spot at; int id; } Mark;
    struct Local { int a[5]; };
    typedef struct Local Local;
    typedef struct { char c; Local v; int id; } Holder;
    Mark m[2] = {{{1, 2}, 3}, {{4, 5}, 6}};
    Holder h = {1, {{2, 3, 4, 5, 6}}, 7};
    memset(&m[0].at, 0, sizeof m[0].at);
    return (int)sizeof(Mark) * 10000 + (int)sizeof(Holder) * 100 + m[0].id * 10 + h.id + m[1].id + h.v.a[4];
}

int main(void) {
    static Node kept[2];
    Node *heap = calloc(3, sizeof(Node)), local[2] = {{{7, 8}, 9}}, copy;
    if (!heap) return 1;
    printf("Node %d Row %d Tree %d Mixed %d Either %d\n", (int)sizeof(Node), (int)sizeof(Row), (int)sizeof(Tree), (int)sizeof(Mixed), (int)sizeof(Either));
    printf("Pointers %d Paired %d Board %d Late %d Keeper %d\n", (int)sizeof(Pointers), (int)sizeof(Paired), (int)sizeof(Board), (int)sizeof(Late), (int)sizeof(Keeper));
    printf("id at %d %d %d %d %d %d %d\n", (int)offsetof(Node, id), (int)offsetof(Row, id), (int)offsetof(Tree, id), (int)offsetof(Mixed, id), (int)offsetof(Board, id), (int)offsetof(Paired, id), (int)offsetof(Keeper, id));
    printf("bytes %d %d %d\n", (int)sizeof(NodeBytes), (int)sizeof file_bytes, file_bytes[sizeof(Row)]);
    for (int i = 0; i < 3; i++) { heap[i] = make_node(i); heap[i].at.y += i; }
    memset(&heap[1].at, 0, sizeof(Point));
    copy = heap[2];
    kept[1] = copy;
    printf("%d %d %d %d\n", heap[0].id, heap[1].id, node_id(heap[2]), (int)((char *)&heap[2] - (char *)heap));
    printf("%lld %d %lld %d %d\n", file_nodes[1].at.x, file_nodes[1].id, local[0].at.y, local[0].id, kept[1].id);
    Late late = {{1, 2}, {{3, 4}, 5}, 6};
    Keeper keeper = {late, 8};
    printf("%d %d %lld\n", late_id(&keeper.late), keeper.id, keeper.late.node.at.y);
    Tree leaf = {0, 0, {1, 2}, 3}, root = {&leaf, 0, {4, 5}, 6};
    printf("%d %lld %d\n", root.id, root.left->at.y, root.left->id);
    Deep deep = {{1, {2, 3}, 4}, 0, {{5, {6, 7}, 8}, {9, {10, 11}, 12}}, 13};
    deep.to = &deep.more[1];
    printf("%d %d %d %lld %d\n", (int)sizeof(Deep), (int)sizeof(struct Inner), deep.to->id, deep.to->at.y, deep.id);
    printf("%d\n", in_block());
    free(heap);
    return 0;
}
