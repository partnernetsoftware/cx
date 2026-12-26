/* C99 6.6p9: the address of an element of a table that a block declares again is a constant. */
#include <stdio.h>
typedef int F(int);
typedef int (*PF)(int);
static int add(int x) { return x + 1; }
static int twice(int x) { return x * 2; }
PF n[2] = { add, twice };
PF empty[3];
int main(void) {
    extern PF n[2], empty[3];
    static void *p = &n[1];
    static void *q = empty + 2;
    static void *r = n;
    printf("%d %d %d\n", p == (void *)(n + 1), q == (void *)&empty[2], r == (void *)n);
    printf("%d\n", (*(PF *)p)(21));
    return 0;
}
