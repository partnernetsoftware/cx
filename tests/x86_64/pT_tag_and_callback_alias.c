/* C99 6.2.3p1: a tag and a typedef may have one name. */
#include <stdio.h>
struct T { int a, b, c; };
typedef int F(int);
typedef F *T;
typedef F *U;
struct U { int a[5]; };
static int add(int x) { return x + 1; }
T g = add;
int main(void) {
    T p = 0;
    struct T s = { 1, 2, 3 };
    printf("%d %d %d\n", p == 0, (int)sizeof(T), (int)sizeof(struct T));
    p = add;
    printf("%d %d %d\n", p(s.c), g(1), (int)sizeof s);
    U u = add;
    struct U r = { { 6 } };
    printf("%d %d %d\n", u(r.a[0]), (int)sizeof(U), (int)sizeof(struct U));
    return 0;
}
