// covers: C99-6.5.2.5 6.2.4
#include <stdio.h>
struct Pair { int x, y; };
int main(void) {
    int sum = 0;
    for (int i = 1; i < 4; i++) {
        struct Pair *a = &(struct Pair){i, 2 * i};
        struct Pair *b = &(struct Pair){.y = i + 1};
        a->y += b->y;
        sum += a->x + a->y + b->x;
    }
    printf("%d\n", sum);
    return 0;
}
