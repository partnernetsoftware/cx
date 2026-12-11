#include <stdio.h>

struct Inner {
    int a;
    int b;
};

struct Outer {
    struct Inner in;
    int c;
};

struct ArrS {
    int v[3];
    int tail;
};

int main(void) {
    struct Outer o = { { 1, 2 }, 3 };
    struct ArrS ar = { { 1, 2, 3 }, 4 };
    o = (struct Outer){ { 11, 22 }, 33 };
    ar = (struct ArrS){ { 4, 5, 6 }, 7 };
    printf("%d %d %d | %d %d %d %d\n",
           o.in.a, o.in.b, o.c, ar.v[0], ar.v[1], ar.v[2], ar.tail);
    o = (struct Outer){ .c = 99, .in = { .b = 88 } };
    printf("%d %d %d\n", o.in.a, o.in.b, o.c);
    return 0;
}
