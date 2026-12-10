#include <stdio.h>

struct Item { long a; long b; int c; };
struct Slot { int before; struct Item value; int after; };

int main(void) {
    struct Item x, y, a[2];
    struct Slot s;
    struct Item *p = &a[0];
    int i = 0;
    x.a = 101; x.b = -902; x.c = 37;
    y.a = 0; y.b = 0; y.c = 0;
    s.before = 21; s.after = 22;
    s.value.a = 0; s.value.b = 0; s.value.c = 0;
    a[0].a = 0; a[0].b = 0; a[0].c = 0;
    a[1].a = 0; a[1].b = 0; a[1].c = 0;
    y = x;
    s.value = x;
    *p = x;
    a[++i] = x;
    x.a = 0; x.b = 0; x.c = 0;
    if (y.a != 101 || y.b != -902 || y.c != 37) return 11;
    if (s.value.a != 101 || s.value.b != -902 || s.value.c != 37) return 12;
    if (a[0].a != 101 || a[0].b != -902 || a[0].c != 37) return 13;
    if (a[1].a != 101 || a[1].b != -902 || a[1].c != 37) return 14;
    if (s.before != 21 || s.after != 22 || i != 1) return 15;
    printf("BLOCK_ASSIGN MATCH\n");
    return 0;
}
