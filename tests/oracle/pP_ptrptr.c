/* Pointer-to-pointer through a parameter: the shape the cx x86_64 backend
 * miscompiled inside its own preprocessor (2026-12-10). */
#include <stdio.h>

static int rd(const char **pp) { return **pp; }
static void adv(const char **pp) { (*pp)++; }
static int idx(const char **pp) { return (*pp)[0]; }
static void bump(int **pp) { (*pp)[1] += 11; }
static int walk(const char **pp, char stop) {
    int n = 0;
    while (**pp && **pp != stop) { n += **pp; (*pp)++; }
    return n;
}

int main(void) {
    const char *s = "abcdef";
    const char *p = s;
    printf("rd=%d\n", rd(&p));
    adv(&p); adv(&p);
    printf("off=%d idx=%d\n", (int)(p - s), idx(&p));
    int a[3] = {1, 2, 3};
    int *q = a;
    bump(&q); bump(&q);
    printf("a=%d,%d,%d\n", a[0], a[1], a[2]);
    p = s;
    int w = walk(&p, 'd');
    printf("walk=%d rest=%s\n", w, p);
    return 0;
}
