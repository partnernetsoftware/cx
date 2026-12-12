#include <stdio.h>

struct Packet {
    unsigned char tag;
    union {
        unsigned long long raw;
        struct { unsigned short value; unsigned char state; };
    };
    struct { int count; unsigned int flag : 3; };
};

static void adjust(struct Packet *p) {
    p->value = 205;
    p->flag = 6;
}

int main(void) {
    struct Packet p;
    p.tag = 7;
    p.raw = 0;
    p.count = -4;
    p.flag = 1;
    adjust(&p);
    p.state = 9;
    printf("%d %d %d %d %d %d %llu\n", (int)sizeof(struct Packet), (int)p.tag,
           (int)p.value, (int)p.state, p.count, (int)p.flag, p.raw);
    return 0;
}
