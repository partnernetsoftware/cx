#include <stdio.h>

struct Pair { int a; int b; };
static struct Pair make(int n) {
    struct Pair p = {n, n + 3};
    return p;
}
static struct Pair fixed(void) { return make(-4); }
static int plus(int a, int b) { return a + b; }
static int minus(int a, int b) { return a - b; }
typedef int (*Binary)(int, int);
static Binary choose(int n) { return n ? plus : minus; }
static int invoke(Binary f, int a, int b) { return f(a, b); }

static int constant(void) { return -12; }
typedef int (*Constant)(void);
static Constant get_constant(void) { return constant; }

int main(void) {
    struct Pair (*array[2])(int) = {make, make};
    struct Pair (*local)(int) = array[1];
    static struct Pair (*saved)(void) = fixed;
    struct Pair p = local(7);
    struct Pair q = saved();
    int a = choose(0)(2, 9);
    int b = invoke(choose(1), 2, 9);
    int d = get_constant()();
    p = array[0](p.b);
    printf("%d %d %d %d %d %d %d %d\n", p.a, p.b, q.a, q.b,
           (*local)(5).b, a, b, d);
    return 0;
}
