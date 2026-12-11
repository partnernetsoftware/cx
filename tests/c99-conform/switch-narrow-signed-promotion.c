// covers: C99-6.8.4.2 6.3.1.1
#include <stdio.h>

static int decode(signed char c, int offset)
{
    switch (c + offset) {
    case -1: return 13;
    case 255: return 29;
    case '0': return 43;
    default: return 7;
    }
}

int main(void)
{
    signed char data[] = {-1, '0', 1};
    int a = decode(data[0], 0);
    int b = decode(data[1], 0);
    int c = decode(data[0], 256);
    int d = decode(data[2], 0);
    printf("%d %d %d %d\n", a, b, c, d);
    return 0;
}
