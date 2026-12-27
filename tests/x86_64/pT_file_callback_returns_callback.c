/* C99 6.7.5.3: a pointer in a file to a function whose result is a typedef of a pointer to a function. */
#include <stdio.h>
typedef int F(int);
typedef F *T;
typedef int (*PF)(int);
static int add(int x) { return x + 1; }
static T choose(int x) { return x ? add : 0; }
PF (*p)(int);
static T (*q)(int) = choose;
int main(void) {
    printf("%d %d\n", p == 0, q(0) == 0);
    p = choose;
    printf("%d %d %d\n", p(1)(4), (*q)(1)(5), (int)sizeof p);
    return 0;
}
