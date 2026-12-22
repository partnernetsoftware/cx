/* A member whose type is an array typedef is aligned as its element is. */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

typedef float Vec[3];
typedef Vec Mat[2];
typedef unsigned char Mac[6];
typedef unsigned char Id[16];
typedef short Trio[3];
typedef double Pair[2];
typedef enum { OFF, ON } State;
typedef State States[3];

struct Vertex { Vec pos; Vec normal; };
struct Frame { Mac to; Mac from; short kind; };
struct Record { Id id; int n; };
struct Mixed { char a; Vec v; char b; Trio t; char c; Pair d; char e; };
struct Outer { char a; struct Vertex v[2]; Mat m; Mac k; States s; char z; };
union Either { Vec v; int i; };
union Bytes { Mac m; char c; };
struct __attribute__((packed)) Tight { char a; Vec v; Pair d; char z; };

#define AT(type, field) (int)offsetof(type, field)

static struct Frame frames[2];
static struct Frame same(struct Frame f) { return f; }
static int last(char pad, struct Frame f, int n) { return ((unsigned char *)&f)[11] * n + pad; }

int main(void) {
    struct Frame f, *p = frames;
    int i, sum = 0;
    typedef int Local[3];
    struct Inner { char a; Local l; char z; };

    printf("vertex %d %d\n", (int)sizeof(struct Vertex), AT(struct Vertex, normal));
    printf("frame %d %d %d\n", (int)sizeof(struct Frame), AT(struct Frame, from), AT(struct Frame, kind));
    printf("record %d %d\n", (int)sizeof(struct Record), AT(struct Record, n));
    printf("mixed %d %d %d %d %d %d %d\n", (int)sizeof(struct Mixed), AT(struct Mixed, v), AT(struct Mixed, b),
           AT(struct Mixed, t), AT(struct Mixed, c), AT(struct Mixed, d), AT(struct Mixed, e));
    printf("outer %d %d %d %d %d %d\n", (int)sizeof(struct Outer), AT(struct Outer, v), AT(struct Outer, m),
           AT(struct Outer, k), AT(struct Outer, s), AT(struct Outer, z));
    printf("unions %d %d\n", (int)sizeof(union Either), (int)sizeof(union Bytes));
    printf("packed %d %d %d %d\n", (int)sizeof(struct Tight), AT(struct Tight, v), AT(struct Tight, d), AT(struct Tight, z));
    printf("block %d %d %d\n", (int)sizeof(struct Inner), AT(struct Inner, l), AT(struct Inner, z));

    for (i = 0; i < (int)sizeof f; i++) ((unsigned char *)&f)[i] = (unsigned char)(i + 1);
    p++;
    *p = same(f);
    for (i = 0; i < (int)sizeof frames; i++) sum = sum * 3 + ((unsigned char *)frames)[i];
    printf("data %d %d %d %d\n", (int)((char *)p - (char *)frames), f.kind == p->kind, last(1, f, 10), sum);
    return 0;
}
