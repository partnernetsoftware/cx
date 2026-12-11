// covers: C99-6.3.2.1 C99-6.5.6 C99-6.7.8
#include <stdio.h>

int main(void) {
    short a[2][2][3] = {{{4}, {6, 7}}, {{8, 9}, {10}}};
    short (*p)[3] = &a[1][1];
    short (*q)[3] = &a[1][0];
    short (**pp)[3] = &p;
    int previous = (*(p - 1))[1];
    printf("%d %d %d %d %d %d %d\n", (int)(p - q), previous, p[0][2],
           a[0][1][1], (int)sizeof *p, (int)sizeof *pp, (*pp)[-1][1]);
    return 0;
}
