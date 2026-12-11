#include <stdio.h>
#include <stdint.h>

struct Inner { int32_t x; int32_t y; };
union Mix { uint32_t u; int32_t s; };
struct State {
    struct Inner in;
    union Mix mx;
    int32_t tail;
};

int main(void) {
    struct State a = { { 11, -22 }, { 333u }, 44 };
    struct State b = { { 1, 2 }, 555u, 66 };
    struct State c = { .in = { 7, 8 }, .mx = { .s = -9 }, .tail = 10 };
    printf("%d %d %u %d | %d %d %u %d | %d %d %d %d\n",
           a.in.x, a.in.y, a.mx.u, a.tail,
           b.in.x, b.in.y, b.mx.u, b.tail,
           c.in.x, c.in.y, c.mx.s, c.tail);
    return 0;
}
