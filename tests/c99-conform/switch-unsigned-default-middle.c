// covers: C99-6.8.4.2 6.3.1.3
#include <limits.h>
#include <stdio.h>

static int route(unsigned x)
{
    int v = 0;
    switch (x) {
    case 'A': v = 5; break;
    default: v = 11;
    case 2U: v += 7; break;
    case -1: v = 29; break;
    }
    return v;
}

int main(void)
{
    printf("%d %d %d %d\n", route('A'), route(0U), route(2U), route(UINT_MAX));
    return 0;
}
