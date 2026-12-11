// covers: C99-6.3.2.3 C99-6.5.15
#include <stdio.h>

static int x = 7;
static const int y = 11;
static const int *select_cell(int n) {
    int *p = &x;
    const int *q = &y;
    return n < 0 ? (void *)0 : (n ? q : p);
}

int main(void) {
    const int *p = select_cell(0);
    const int *q = select_cell(1);
    const int *r = select_cell(-1);
    printf("%d %d %d %d %d\n", *p, *q, r == 0, (1 ? p : 0) == p,
           (0 ? (void *)0 : q) == q);
    return 0;
}
