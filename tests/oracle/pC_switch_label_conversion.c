#include <limits.h>
#include <stdio.h>

static int first(unsigned int x)
{
    int v = 0;
    switch (x) {
    default: v = 2;
    case 9: v += 3; break;
    case -1: v = 7; break;
    }
    return v;
}

static int middle(unsigned int x)
{
    int v = 0;
    switch (x) {
    case -2: v = 11;
    default: v += 13;
    case 'a': v += 17; break;
    }
    return v;
}

static int last(int x)
{
    int v = 0;
    switch (x) {
    case -4: v = 19;
    case 0: v += 23; break;
    default: v = 29;
    }
    return v;
}

int main(void)
{
    int a = first(UINT_MAX), b = first(1), c = first(9);
    int d = middle(UINT_MAX - 1), e = middle(0), f = middle('a');
    int g = last(-4), h = last(0), i = last(1);
    printf("%d %d %d | %d %d %d | %d %d %d\n", a, b, c, d, e, f, g, h, i);
    return 0;
}
