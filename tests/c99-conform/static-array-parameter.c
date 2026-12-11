// covers: C99-6.7.5.3
#include <stdio.h>
static int update(int a[static 4], const int b[static 4]) {
    a[3] += b[0];
    return a[3] - a[0];
}
int main(void) {
    int a[4] = {2, 4, 6, 8};
    int b[4] = {7, 9, 11, 13};
    int n = update(a, b);
    printf("%d %d\n", n, a[3]);
    return 0;
}
