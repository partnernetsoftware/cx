/* typeof of a pointer to an array (GNU C, C23 6.7.2.5): the element stays that of the pointer, whatever other
 * typedef has the same extent. */
#include <stdio.h>

typedef char letters[3];
typedef int numbers[4];
typedef const int constants[5];
typedef double trio[3];

int grid[2][3] = { { 1, 2, 3 }, { 4, 5, 6 } };
int wide[2][4] = { { 1, 2, 3, 4 }, { 5, 6, 7, 8 } };
double reals[2][3] = { { 1.5, 2.5, 3.5 }, { 4.5, 5.5, 6.5 } };
unsigned char bytes[2][3] = { { 250, 251, 252 }, { 253, 254, 255 } };
_Bool flags[2][2] = { { 0, 1 }, { 1, 0 } };
int five[2][5];

int main(void) {
    int (*p)[3] = grid;
    __typeof__(p) q = p;
    printf("%d %d\n", q[1][2], (int)sizeof *q);
    numbers *r = wide;
    __typeof__(r) s = r;
    printf("%d %d\n", s[1][2], (int)sizeof *s);
    trio *d = reals;
    __typeof__(d) e = d;
    printf("%g %d\n", e[1][1], (int)sizeof *e);
    unsigned char (*b)[3] = bytes;
    __typeof__(b) c = b;
    printf("%d %d\n", c[1][2], (int)sizeof *c);
    _Bool (*f)[2] = flags;
    __typeof__(f) h = f;
    h[1][1] = 4;
    printf("%d %d\n", flags[1][1], (int)sizeof *h);
    int (*w)[5] = five;
    __typeof__(w) x = w;
    x[1][4] = 7;
    printf("%d %d\n", five[1][4], (int)sizeof(letters) + (int)sizeof(constants));
    return 0;
}
