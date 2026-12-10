#include <stdio.h>

struct Bits {
    signed int x : 5;
    unsigned int u : 7;
};

static struct Bits data;
static int calls;
static int rhs(void) { calls++; return 9; }
static int widths[sizeof(data.x + 0)];

int main(void) {
    struct Bits *p = &data;
    p->x = -3;
    p->u = 11;
    size_t unevaluated = sizeof(p->x + rhs());
    printf("%zu %zu %zu %zu %zu %d %d\n",
           sizeof(p->x + 0), sizeof(p->u + 0ULL), sizeof((p->x) + 0),
           unevaluated, sizeof widths, calls, p->x);
    return 0;
}
