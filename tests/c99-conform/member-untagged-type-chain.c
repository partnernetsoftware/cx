// covers: C99-6.5.2.3 6.7.2.1
#include <stdio.h>

struct Outer {
    union {
        struct { int lane[2]; } data;
        unsigned int other;
    } payload;
};

int main(void)
{
    struct Outer nodes[] = {{{{ {3, 5} }}}, {{{ {7, 11} }}}};
    struct Outer *p = nodes + 1;
    p->payload.data.lane[0] += nodes[0].payload.data.lane[1];
    printf("%d %d %d\n", nodes[0].payload.data.lane[0],
           (p - 1)->payload.data.lane[1], p->payload.data.lane[0]);
    return 0;
}
