/* A pointer to a function without a prototype: initializers, and what it is compatible with (C99 6.7.5.3p15). */
#include <stdio.h>
static int none() { return 7; }
static int with(void) { return 8; }
static int one(int a) { return a + 1; }
static double real(double a) { return a * 2; }
static int narrow(char a) { return a; }
static int low(float a) { return (int)a; }
static int more(int n, ...) { return n; }
int (*a)() = none;
int (*b)() = &with;
static int (*c)() = one;
double (*d)() = real;
int (*e)(void) = none;
int (*t[3])() = {none, with, one};
struct { int k; int (*f)(); } s = {1, none};
int (**pp)() = &a;
#define NOPROTO(f) _Generic(&f, int (*)(): 1, default: 0)
int main(void) {
    static int (*l)() = none;
    int (*m)() = with;
    printf("%d %d %d %.1f %d\n", a(), b(), c(4), d(1.5), e());
    printf("%d %d %d %d %d %d %d\n", t[0](), t[1](), t[2](1), s.f(), (*pp)(), l(), m());
    printf("%d %d %d %d %d %d\n", NOPROTO(none), NOPROTO(with), NOPROTO(one), NOPROTO(narrow), NOPROTO(low), NOPROTO(more));
    printf("%d %d\n", _Generic(&with, int (*)(void): 1, default: 0), _Generic(a, int (*)(int): 1, int (*)(char): 2, default: 0));
    return low(1.0f) + narrow(0) + more(0) + (int)real(0) - 1;
}
