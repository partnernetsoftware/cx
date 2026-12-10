#include <stdio.h>

struct A { int x; };
struct B { int x; };

static int f_int(void) { return 11; }
static int f_long(void) { return 22; }

int main(void) {
    int i = 0;
    long l = 0;
    char c = 0;
    char *s = "hi";
    struct A a = {1};
    struct B b = {2};
    printf("%d %d %d %d %d %d %d\n",
        _Generic(i, int: 1, long: 2, default: 9),
        _Generic(l, int: 1, long: 2, default: 9),
        _Generic(c, char: 3, int: 1, default: 9),
        _Generic(s, char *: 4, int *: 5, default: 9),
        _Generic(a, struct A: 6, struct B: 7, default: 9),
        _Generic(b, struct A: 6, struct B: 7, default: 9),
        _Generic(i, int: f_int, long: f_long)());
    return 0;
}
