// covers: C99-6.5.15 6.3.2.1
#include <stdio.h>

static int read_at(int flag, int a[2], const int b[2], int i)
{
    return (flag ? a : b)[i];
}

int main(void)
{
    int a[] = {11, 23};
    const int b[] = {41, 59};
    printf("%d %d %d\n", read_at(1, a, b, 1), read_at(0, a, b, 0),
           (1 ? a : b) == a);
    return 0;
}
