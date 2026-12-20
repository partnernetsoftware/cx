/* GNU zero-length trailing array. */
#include <stdio.h>
#include <stdlib.h>
struct Buf { unsigned n; int v[0]; };
int main(void) {
    struct Buf *b = malloc(sizeof(struct Buf) + 5 * sizeof(int));
    b->n = 5;
    for (unsigned i = 0; i < b->n; i++) b->v[i] = (int)(i * 10 + 1);
    printf("%d %d %d %d\n", (int)sizeof(struct Buf), b->v[0], b->v[4], b->v[2] + b->v[3]);
    free(b);
    return 0;
}
