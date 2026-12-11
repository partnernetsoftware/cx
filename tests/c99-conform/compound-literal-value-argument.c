// covers: C99-6.5.2.5
#include <stdio.h>

struct Pair { int x, y; };
static int score(struct Pair p, int bias) {
    p.x += bias;
    return p.x * 10 + p.y;
}

int main(void) {
    int n = 4;
    printf("%d %d\n", score((struct Pair){n, 2}, 3),
           score((struct Pair){.y = n + 1}, 2));
    return 0;
}
