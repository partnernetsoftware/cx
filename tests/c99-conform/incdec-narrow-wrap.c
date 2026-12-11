// covers: C99-6.5.2.4 C99-6.5.3
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned char c = UCHAR_MAX;
    unsigned short s = 0;
    signed char n = -3;
    short m = 11;
    int a = c++, b = --c, d = s--, e = ++s;
    int f = n++, g = --m;
    printf("%d %d %d %d %d %d; %d %d %d %d\n", a, b, d, e, f, g, c, s, n, m);
    return 0;
}
