// covers: C99-6.5.2.5 C99-6.7.8
#include <stdio.h>

struct Pair { int row[2]; int mark; };
struct View { int *p; int *q; };

int main(void) {
    struct View v = { .p = &(struct Pair){ .row = { 4, 9 }, .mark = 2 }.row[1],
                      .q = &(int){ 17 } };
    int before = v.p[-1] + *v.p;
    v.p[-1] += *v.q;
    printf("%d %d %d %d\n", before, v.p[-1], *v.p, *v.q);
    return 0;
}
