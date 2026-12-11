// covers: C99-6.5.2.3
#include <stdio.h>
struct Pair { int lo, hi; };
union Entry { int scalar; struct Pair pair; };
struct Store { union Entry *entry; };
int main(void) {
    union Entry u;
    struct Store s = {&u};
    struct Store *p = &s;
    p->entry->scalar = 32;
    int scalar = u.scalar;
    p->entry->pair = (struct Pair){4, 9};
    p->entry->pair.hi = scalar + 1;
    printf("%d %d %d\n", scalar, u.pair.lo, u.pair.hi);
    return 0;
}
