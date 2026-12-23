/* A program may have a function cx_fmt of its own: its calls go there, with its parameter types. */
#include <stdio.h>
#ifndef __CX_LINUX_TAPE__ /* Tape keeps the name for the library */
int cx_fmt(int a, double b);
static int twice(int a) { return cx_fmt(a, 2.5) * 2; }
int cx_fmt(int a, double b) { return a + (int)(b * 2); }
static int wrong(void) {
    int (*p)(int, double) = cx_fmt;
    int got[4];
    got[0] = cx_fmt(3, 1.5);
    got[1] = cx_fmt(3.75, 4);
    got[2] = twice(1);
    got[3] = p(5, 0.5);
    if (got[0] == 6 && got[1] == 11 && got[2] == 12 && got[3] == 6) return 0;
    printf("%d %d %d %d, not 6 11 12 6\n", got[0], got[1], got[2], got[3]);
    return 1;
}
#endif
int main(void) {
#ifndef __CX_LINUX_TAPE__
    if (wrong()) return 1;
#endif
    puts("cx_fmt of the program end");
    return 0;
}
