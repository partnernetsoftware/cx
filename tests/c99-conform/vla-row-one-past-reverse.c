// covers: C99-6.5.6 C99-6.7.5.2
#include <stdio.h>

static int go(int n) {
    int a[3][n];
    int (*p)[n] = a + 3;
    for (int i = 0; i < 3; ++i) a[i][n - 1] = i + 2;
    int total = 0;
    while (p != a) {
        --p;
        total = total * 10 + (*p)[n - 1];
    }
    return total;
}
int main(void) { printf("%d %d\n", go(2), go(7)); return 0; }
