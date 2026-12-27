/* C99 6.5.6p8: T (*p)[2] with typedef F *T steps over a whole row, as a parameter and a member. */
#include <stdio.h>
typedef int F(int);
typedef F *T;
static int add(int x) { return x + 1; }
static int twice(int x) { return x * 2; }
F *n[2] = { add, twice };
struct S { int k; T (*row)[2]; };
static int parameter(T (*p)[2]) {
    char *start = (char *)p;
    int step = (int)((char *)(p + 1) - (char *)p), index = (int)((char *)&p[1] - (char *)p);
    p++;
    printf("%d %d %d %d\n", step, index, (int)((char *)p - start), (int)sizeof *p);
    p--;
    return (*p)[1](21);
}
int main(void) {
    struct S s = { 0, &n };
    printf("%d\n", parameter(&n));
    printf("%d %d\n", (int)((char *)(s.row + 1) - (char *)s.row), (*s.row)[1](4));
    return 0;
}
