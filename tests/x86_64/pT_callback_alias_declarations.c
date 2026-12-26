/* C99 6.7.5.3: pointers to functions that return a pointer to a function, spelled with typedef names. */
#include <stdio.h>
typedef int F(int);
typedef F *T;
typedef int (*PF)(int);
static int add(int x) { return x + 1; }
static int twice(int x) { return x * 2; }
static T choose(int x) { return x ? twice : add; }
static PF *none(int x) { (void)x; return NULL; }
struct M { T (*n)(int); PF *(*p)(int); const T c; };
extern PF (*late[2])(int);
F *(*table[2])(int);
int declared(int);
int main(void) {
    struct M s = { choose, none, add };
    char n = 'n';
    table[0] = table[1] = late[0] = late[1] = choose;
    {
        extern T (*n)(int);
        n = choose;
        T (*q)(int) = n;
        printf("%d %d %d\n", (int)sizeof n, q == n, n(1)(21));
    }
    printf("%d %d %d\n", s.n(1)(21), (*s.n)(0)(21), s.p(1) == NULL && (*s.p)(1) == NULL);
    printf("%d %d\n", _Generic(&s.c, const T *: 1, default: 2), s.c(4));
    printf("%d %d\n", (int)sizeof late, late[1](1)(8));
    printf("%d %d\n", (int)((char *)(&table + 1) - (char *)table), table[0](0)(2));
    printf("%d %c\n", _Generic(&declared, int (*)(int): 1, default: 0), n);
    return declared(0);
}
T (*n)(int);
PF (*late[2])(int);
int declared(int x) { return x; }
