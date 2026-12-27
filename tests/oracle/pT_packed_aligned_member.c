/* An alignment written on a member holds in a packed record too: packed removes only the natural alignment of a type.
 * Offsets, sizes, values, neighbours and object bytes; #pragma pack still bounds the request. */
#include <stdio.h>
#include <string.h>
#include <stddef.h>

#define PK __attribute__((packed))
#define AL(n) __attribute__((aligned(n)))

struct PK Head { char tag; AL(4) int len; short kind; AL(8) long long id; char end; };
struct PK Low { char tag; AL(2) int half; AL(4) long long wide; char end; };
struct PK Lead { char tag; AL(8) char body[3]; int raw; };
typedef struct { char tag; AL(8) double real; float part; } PK Tail;
struct Inner { int a; char b; };
struct PK Nest { char tag; AL(4) struct Inner in; struct Inner row[2]; AL(8) short *ptr; };
union PK Any { char tag; AL(4) int word; char text[5]; };
struct Hold { char tag; union Any any; char end; };
struct PK C11 { char tag; _Alignas(8) int word; char end; };
#pragma pack(2)
struct PK Half { char tag; AL(8) int word; char mid; long long id; };
#pragma pack()

static struct Head table[2] = {{1, 2, 3, 4, 5}, {6, 7, 8, 9, 10}};
static struct Low low = {1, -2, -3, 4};

static void bytes(const char *n, const void *p, int size) {
    const unsigned char *b = p;
    printf("%s %d:", n, size);
    for (int i = 0; i < size; i++) printf(" %02x", b[i]);
    printf("\n");
}
#define AT(t, m) (int)offsetof(t, m)
#define BOTH(t) (int)sizeof(t), (int)_Alignof(t)

int main(void) {
    printf("%d %d: %d %d %d %d\n", BOTH(struct Head), AT(struct Head, len), AT(struct Head, kind),
           AT(struct Head, id), AT(struct Head, end));
    printf("%d %d: %d %d %d\n", BOTH(struct Low), AT(struct Low, half), AT(struct Low, wide), AT(struct Low, end));
    printf("%d %d: %d %d\n", BOTH(struct Lead), AT(struct Lead, body), AT(struct Lead, raw));
    printf("%d %d: %d %d\n", BOTH(Tail), AT(Tail, real), AT(Tail, part));
    printf("%d %d: %d %d %d\n", BOTH(struct Nest), AT(struct Nest, in), AT(struct Nest, row), AT(struct Nest, ptr));
    printf("%d %d, %d %d: %d %d\n", BOTH(union Any), BOTH(struct Hold), AT(struct Hold, any), AT(struct Hold, end));
    printf("%d %d: %d %d\n", BOTH(struct C11), AT(struct C11, word), AT(struct C11, end));
    printf("%d %d: %d %d %d\n", BOTH(struct Half), AT(struct Half, word), AT(struct Half, mid), AT(struct Half, id));
    bytes("table", table, sizeof table);
    bytes("low", &low, sizeof low);
    struct Head h[2];
    memset(h, 0xee, sizeof h);
    h[0].tag = 1; h[0].len = -2; h[0].kind = 3; h[0].id = 0x0102030405060708LL; h[0].end = 4;
    h[1] = table[1];
    h[1].len += h[0].len--; h[1].id -= h[0].id;
    printf("%d %d %d %lld %d\n", h[0].tag, h[0].len, h[0].kind, h[0].id, h[0].end);
    printf("%d %d %d %lld %d\n", h[1].tag, h[1].len, h[1].kind, h[1].id, h[1].end);
    Tail t = {7, 1.5, 2.5f};
    struct Nest n = {1, {2, 3}, {{4, 5}, {6, 7}}, &h[0].kind};
    printf("%d %g %g %d %d %d %d\n", t.tag, t.real, t.part, n.in.a, n.row[1].a, n.row[1].b, *n.ptr);
    printf("%d %d\n", (int)((size_t)&h[1].len % 4), (int)((size_t)&h[1].id % 8));
    return 0;
}
