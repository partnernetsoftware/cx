// covers: C99-6.5.2.5
#include <stdio.h>

struct Cell { int n; int a[2]; };

static int by_value(struct Cell c) { return c.n + c.a[1]; }

int main(void) {
    int calls = 0;
    int pre = ++(struct Cell){++calls, {3, 4}}.n;
    int post = ((struct Cell){13, {3, 4}}.n)--;
    int dec = --(((struct Cell){13, {3, 4}}).a[1]);
    int assign = (((struct Cell){13, {3, 4}}).a[0] += 7);
    int set = (((struct Cell){1, {3, 4}}).n = 8);
    int *p = &((struct Cell){2, {5, 9}}).a[1];
    printf("%d %d %d %d %d %d %d %d\n", pre, post, dec, assign, set,
           *p, by_value((struct Cell){3, {5, 7}}), calls);
    int elem = ++((int[3]){2, 5, 8})[1];
    int old = (((int[]){2, 5, 8})[2])--;
    int *q = &((int[3]){7, 8, 9})[2];
    printf("%d %d %d\n", elem, old, *q);
    return 0;
}
