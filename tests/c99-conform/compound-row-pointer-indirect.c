// covers: C99-6.5.16.2 6.5.6
#include <stdio.h>

int main(void)
{
    int a[4][3] = {{2, 3, 5}, {7, 11, 13}, {17, 19, 23}, {29, 31, 37}};
    int (*p)[3] = a;
    int (**q)[3] = &p;
    int i = 1;
    int x = (*(p += i++))[2];
    int y = (*(*q += i))[0];
    int z = (*(*q -= 1))[1];
    printf("%d %d %d %d %d\n", x, y, z, i, (int)(p - a));
    return 0;
}
