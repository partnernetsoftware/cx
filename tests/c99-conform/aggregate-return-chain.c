// covers: C99-6.5.16.1 C99-6.8.6.4
#include <stdio.h>

struct One { int a; };
struct Two { int a, b; };
struct Three { int a, b, c; };
struct Four { int a, b, c, d; };
union Pair { struct Two two; unsigned char bytes[8]; };
static struct One one(int x) { struct One s = {x}; return s; }
static struct Two two(int x) { struct Two s = {x, x + 1}; return s; }
static struct Three three(int x) { struct Three s = {x, x + 1, x + 2}; return s; }
static struct Four four(int x) { struct Four s = {x, x + 1, x + 2, x + 3}; return s; }
static union Pair pair(int x) { union Pair u; u.two = two(x); return u; }

int main(void) {
    struct Three a, b;
    union Pair u, v;
    a = b = three(10);
    u = v = pair(20);
    a.b = 99;
    u.two.b = 98;
    printf("%d %d %d %d %d %d %d %d\n", one(2).a, two(4).b, four(6).d,
           a.a, a.b, b.b + b.c, v.two.a, v.two.b);
    return 0;
}
