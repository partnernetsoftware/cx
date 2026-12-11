// covers: C99-6.3.2.3 C99-6.5.6
#include <stddef.h>
#include <stdio.h>

struct Box { unsigned char bytes[3]; };
static unsigned int visit(struct Box *obj) {
    void *opaque = obj;
    unsigned char *base = opaque;
    unsigned char *next = base + 2;
    *next = (unsigned char)(base[0] + base[1]);
    ptrdiff_t distance = next - base;
    return (unsigned int)distance + 10u * obj->bytes[2];
}

int main(void) {
    struct Box box = { {7, 13, 0} };
    printf("%u\n", visit(&box));
    return 0;
}
