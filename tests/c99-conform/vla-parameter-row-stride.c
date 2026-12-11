// covers: C99-6.7.5.2 6.7.5.3 6.5.3.4 6.5.6
#include <stdio.h>
static int calls;
static int bound(int n) { calls++; return n; }
static void f(int m, int n, int a[m][bound(n)]) {
    n = 1;
    int size = (int)sizeof *a;
    int row = 0;
    int size2 = (int)sizeof a[row++];
    int value = (1 + a)[0][2];
    int distance = (int)((&a[1] + 1) - a);
    a++;
    a[0][1] += 10;
    printf("%d %d %d %d %d %d %d %d\n", size, size2, row, value, distance, a[0][1], calls, n);
}
int main(void) {
    int a[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int b[3][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    f(3, 3, a);
    f(3, 4, b);
    return 0;
}
