// covers: C99-6.5.2.4 C99-6.5.3
#include <stdio.h>
struct Row { int v; };
int main(void) {
    struct Row a[3] = {{4}, {9}, {16}};
    struct Row *p = a;
    int x = (p++)->v;
    int y = (++p)->v;
    int z = (p--)->v++;
    int w = (--p)->v--;
    printf("%d %d %d %d; %d %d %d\n", x, y, z, w, a[0].v, a[2].v, p == a);
    return 0;
}
