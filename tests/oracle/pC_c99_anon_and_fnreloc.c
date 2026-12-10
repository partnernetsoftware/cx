#include <stdio.h>

typedef unsigned char u8;
struct SS { u8 a[3], b; };
struct SS sinit16[] = { { 1 }, 2 };

struct S { u8 a, b; u8 c[2]; };
union UV {
    struct { u8 a, b; };
    struct S s;
};
union UV guv = {{6, 5}};
union UV guv2 = {{.b = 7, .a = 8}};
union UV guv3 = {.b = 8, .a = 7};

struct SSU {
    int y;
    struct { int x; };
};
struct SSU gssu1 = { .y = 5, .x = 3 };
struct SSU gssu2 = { 5, 3 };

struct Wrap { void *func; };
int global;
void inc_global(void) { global++; }
struct Wrap global_wrap[] = {
    ((struct Wrap){inc_global}),
    inc_global,
};

int main(void) {
    printf("%u %u %u %u | %u %u %u %u\n",
           sinit16[0].a[0], sinit16[0].a[1], sinit16[0].a[2], sinit16[0].b,
           sinit16[1].a[0], sinit16[1].a[1], sinit16[1].a[2], sinit16[1].b);
    printf("%u %u | %u %u | %u %u\n", guv.a, guv.b, guv2.a, guv2.b, guv3.a, guv3.b);
    printf("%d %d | %d %d\n", gssu1.y, gssu1.x, gssu2.y, gssu2.x);
    void (*p)(void);
    p = global_wrap[0].func; p();
    p = global_wrap[1].func; p();
    printf("global=%d\n", global);
    return 0;
}
