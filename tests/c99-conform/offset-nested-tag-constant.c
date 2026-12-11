// covers: C99-6.7.2.3 C99-7.17
#include <stddef.h>
#include <stdio.h>

struct Outer {
    int lead;
    union Nested { char bytes[8]; int value; } inside;
    struct NestedRecord { short field[3]; } after;
};
static unsigned char seen[offsetof(struct Outer, after.field[1])];
int main(void) {
    struct Outer o;
    union Nested u;
    struct NestedRecord r;
    u.value = 7;
    r.field[1] = 31;
    o.inside = u;
    o.after = r;
    size_t bytes = (size_t)((unsigned char *)&o.after.field[1] - (unsigned char *)&o);
    printf("%d %d %d %d\n", (int)(bytes == sizeof seen),
           (int)offsetof(struct Outer, inside.bytes[2]), o.inside.value, o.after.field[1]);
    return 0;
}
