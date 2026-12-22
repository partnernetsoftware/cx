#include <stdio.h>
#include <stdlib.h>
static int cmp_i(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}
int main(void) {
    int a[6] = { 42, -3, 19, 0, 7, 19 };
    qsort(a, 6, sizeof(int), cmp_i);
    printf("%d %d %d %d %d %d\n", a[0], a[1], a[2], a[3], a[4], a[5]);
    return (a[0] == -3 && a[1] == 0 && a[2] == 7 && a[3] == 19 && a[4] == 19 && a[5] == 42) ? 0 : 1;
}
