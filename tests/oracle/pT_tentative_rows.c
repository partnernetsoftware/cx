/* C99 6.9.2p5: a tentative array without a bound gets one element; for an array of arrays that is a whole row. */
#include <stdio.h>
int before = 3;
int rows[][3];
int middle = 5;
long long cube[][2][2];
static char tail[4];
int main(void) {
    rows[0][0] = 7; rows[0][2] = 9;
    cube[0][0][1] = 6; cube[0][1][1] = 4;
    tail[0] = 1;
    printf("%d %d %d\n", rows[0][0], rows[0][1], rows[0][2]);
    printf("%d %d %d\n", before, middle, tail[0]);
    printf("%lld %lld %lld %lld\n", cube[0][0][0], cube[0][0][1], cube[0][1][0], cube[0][1][1]);
    printf("%d %d %d\n", (int)sizeof rows[0], (int)sizeof cube[0], (int)sizeof cube[0][1]);
    return 0;
}
