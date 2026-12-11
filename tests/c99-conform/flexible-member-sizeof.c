// covers: C99-6.7.2.1 6.5.3.4
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
struct Blob { size_t count; unsigned char data[]; };
int main(void) {
    struct Blob *p = malloc(sizeof *p + 3);
    if (!p) return 2;
    p->count = 3;
    p->data[0] = 8;
    p->data[2] = 13;
    printf("%d %d %d %d\n", (int)p->count, p->data[0], p->data[2],
           (unsigned char *)p->data == (unsigned char *)p + offsetof(struct Blob, data));
    free(p);
    return 0;
}
