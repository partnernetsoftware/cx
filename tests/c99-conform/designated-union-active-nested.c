// covers: C99-6.7.8 6.5.2.3
#include <stdio.h>

union Slot { int scalar; struct { int a, b, c; } parts; };
struct Table { union Slot values[3]; };

int main(void)
{
    struct Table t = { .values = { [1].parts.b = 9, [2].scalar = 17 } };
    union Slot u = { .scalar = 3, .parts = { .c = 5 } };
    printf("%d %d %d %d %d %d\n", t.values[0].scalar, t.values[1].parts.a,
           t.values[1].parts.b, t.values[2].scalar, u.parts.a, u.parts.c);
    return 0;
}
