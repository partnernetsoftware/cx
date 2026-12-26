/* C99 6.2.1p4: an extern declaration in an inner block hides the local of the outer one. */
#include <stdio.h>
typedef int F(int);
static int add(int x) { return x + 1; }
int main(void) {
    char n = 7;
    {
        extern F *n[2];
        printf("%d %d %d\n", (void *)&n == (void *)&n[0], (int)sizeof n, n[1](4));
    }
    printf("%d\n", n);
    return 0;
}
F *n[2] = { 0, add };
