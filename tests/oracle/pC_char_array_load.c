#include <stdio.h>

struct S { char c[2]; signed char sc; short n[2]; unsigned char u[2]; };
static char global[2];

int main(void) {
    char buf[4];
    long k = 100, i = 60;
    buf[0] = (char)(k + i);
    struct S s;
    s.c[0] = (char)160;
    s.sc = (signed char)161;
    s.n[1] = (short)65000;
    s.u[0] = 160;
    global[0] = (char)162;
    char *p = &buf[0];
    short *q = &s.n[1];
    printf("%d %d %d %d\n", (int)buf[0], buf[0] != (char)(k + i), *p, global[0]);
    printf("%d %d %d %d %d\n", s.c[0], s.sc, s.n[1], *q, s.u[0]);
    return 0;
}
