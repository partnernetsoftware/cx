// covers: C99-6.5.15 6.3.1.8
#include <stdio.h>

static double choose(int flag, unsigned u)
{
    return flag ? 1.5f : u;
}

int main(void)
{
    unsigned u = 16777217U;
    printf("%d %d %d\n", choose(1, u) == 1.5,
           choose(0, u) == 16777216.0,
           choose(0, u) == 16777217.0);
    return 0;
}
