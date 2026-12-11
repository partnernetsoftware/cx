// covers: C99-6.5.16.2 6.3.1.4 6.3.1.8
#include <stdio.h>

int main(void)
{
    int i = -7;
    unsigned short u = 11;
    float f = 3.0f;
    int a = (i *= 0.5);
    int b = (u /= 2.0f);
    double c = (f += 0.5);
    printf("%d %d %d %d %d\n", a, i, b, (int)u, c == 3.5);
    return 0;
}
