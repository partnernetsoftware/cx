// covers: C99-6.7.2.1
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct Packet { int number; unsigned char tag; unsigned char data[]; };
enum { PAYLOAD_OFFSET = offsetof(struct Packet, data) };

int main(void) {
    struct Packet *p = malloc(sizeof *p + 3);
    if (!p) return 2;
    p->number = 41;
    p->tag = 3;
    p->data[0] = 59;
    p->data[2] = 83;
    unsigned char *bytes = (unsigned char *)p;
    printf("%d %zu %zu %u %u %u %d\n", PAYLOAD_OFFSET, sizeof *p,
           offsetof(struct Packet, tag), (unsigned)p->tag,
           (unsigned)bytes[PAYLOAD_OFFSET], (unsigned)bytes[PAYLOAD_OFFSET + 2], p->number);
    free(p);
    return 0;
}
