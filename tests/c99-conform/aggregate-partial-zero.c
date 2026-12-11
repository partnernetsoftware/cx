// covers: C99-6.7.8
#include <stdio.h>

struct Group { int a; int b[3]; void *p; };
static struct Group global[3] = {[1] = {5, {7}}};
static int sum(const struct Group *p) {
    return p->a + p->b[0] + p->b[1] + p->b[2] + (p->p != 0);
}
int main(void) {
    struct Group local[3] = {{3}, {4, {2, 6}}};
    printf("%d %d %d %d %d %d\n", sum(global), sum(global + 1), sum(global + 2),
           sum(local), sum(local + 1), sum(local + 2));
    return 0;
}
