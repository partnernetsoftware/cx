// covers: C99-6.7.5.1 6.7.5.2 6.5.6
#include <stdio.h>
typedef int Row[3];
static Row *two_later(Row *p) { return 2 + p; }
int main(void) {
    Row rows[4] = {{2, 3, 5}, {7, 11, 13}, {17, 19, 23}, {29, 31, 37}};
    Row *p = two_later(rows);
    int prev = (*(p - 1))[2];
    int next = (p + 1)[0][1];
    int distance = (int)((p + 1) - rows);
    printf("%d %d %d %d\n", prev, next, distance, (*p)[0]);
    return 0;
}
