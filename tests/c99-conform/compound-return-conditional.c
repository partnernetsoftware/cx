// covers: C99-6.5.2.5 C99-6.5.15 C99-6.8.6.4
#include <stdio.h>

struct Point { int x, y; };
static struct Point pair(int k) {
    return k ? (struct Point){k, k + 3} : (struct Point){7, 11};
}
int main(void) {
    struct Point a = pair(0), b = pair(9);
    printf("%d %d %d %d\n", a.x, a.y, b.x, b.y);
    return 0;
}
