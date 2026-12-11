// covers: C99-6.7.2.1 C99-6.5.3.4
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct Packet { double stamp; unsigned char tag; unsigned char data[]; };

int main(void) {
    struct Packet *p = malloc(sizeof *p + 9);
    if (!p) return 2;
    p->stamp = 1.5;
    p->tag = 7;
    p->data[0] = 19;
    p->data[8] = 31;
    printf("%zu %zu %d %d %d %d\n", sizeof *p, offsetof(struct Packet, data),
           p->stamp == 1.5, p->tag, p->data[0], p->data[8]);
    free(p);
    return 0;
}
