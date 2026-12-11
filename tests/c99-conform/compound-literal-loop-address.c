// covers: C99-6.5.2.5
#include <stdio.h>

struct Cell { int n; int items[2]; };
int main(void) {
    int total = 0;
    for (int i = 0; i < 4; ++i) {
        struct Cell *p = &(struct Cell){i, {i + 2, 3}};
        p->items[1] += p->n;
        total += p->items[0] * p->items[1];
        total += ++(struct Cell){i, {0, 0}}.n;
    }
    printf("%d\n", total);
    return 0;
}
