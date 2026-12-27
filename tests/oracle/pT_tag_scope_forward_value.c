// covers: C99-6.2.1
// covers: C99-6.7.2.3
/* Every form here also compiles when `struct S;` wrongly keeps the outer tag, or when a block completes the
   incomplete tag of the file: the sizes, strides and members are then wrong. */
#include <stdio.h>

struct S { int x[5]; };
struct Pair { long pad; int b; };
struct Late;
struct Late *late;

static int size(void) {
    struct S;
    struct S *p;
    struct S { short h[3]; };
    p = 0;
    return sizeof *p;
}

static int member(void) {
    struct Pair;
    struct Pair *p;
    struct Pair { int b, c; };
    struct Pair v[2] = {{1, 2}, {3, 4}};
    p = v;
    int first = p->b;
    p++;
    return first * 100 + p->b * 10 + (p == v + 1);
}

static int completed_in_block(void) {
    struct Late { int a; } v = {1};
    return v.a;
}
struct Late { int z, a; };

int main(void) {
    struct Late v = {7, 8};
    late = &v;
    printf("%d %d %d %d\n", size(), member(), completed_in_block(), late->a);
    printf("%d %d\n", (int)sizeof(struct S), (int)sizeof(struct Pair));
    return 0;
}
