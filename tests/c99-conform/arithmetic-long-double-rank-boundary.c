// covers: C99-6.3.1.8 6.5.9
#include <limits.h>
#include <stdio.h>

int main(void)
{
    long s = -3L;
    unsigned int u = 2U;
    unsigned long wide = 2UL;
    double d = 2.0;
    int mixed = (s + u < 0) == (LONG_MAX > UINT_MAX);
    printf("%d %d %d %d %d\n", mixed, s + wide == ULONG_MAX,
           s + wide < 0, s + d == -1.0, (s + u) == (u + s));
    return 0;
}
