// covers: C99-6.5.2.2 C99-6.7.5.3
/* A function whose result is a pointer to a typedef'd function type: the result is called at once, through *, stored,
 * passed on, compared. The arguments convert to the parameter types of the typedef. */
#include <stdio.h>

typedef double real(double);
typedef float mixed(float, int);
typedef int number(int);
typedef void action(int *, int);

static double twice(double x) { return x * 2; }
static double square(double x) { return x * x; }
static float scale(float x, int n) { return x * n; }
static int next(int n) { return n + 1; }
static void store(int *to, int n) { *to = n; }

static real *choose(int k) { return k ? twice : square; }
static real *early(int);
real *late(int k);
static mixed *only(void) { return scale; }
static number *counter(void) { return next; }
static action *writer(void) { return store; }
static real *same(real *f) { return f; }
static real *again(int k) { return choose(k); }
static double apply(real *f, double x) { return f(x); }

static void calls(void) {
    int n = 0;
    char c = 5;
    real *kept = choose(0);
    printf("%g %g\n", choose(1)(3), choose(0)(3));
    printf("%g %g\n", (*choose(1))(3.5f), (**choose(0))(c));
    printf("%g %g\n", only()(3, 2), only()(1.5, 2.75));
    printf("%d %d %g\n", counter()(4.75), counter()(0x100000005L), kept(5));
    writer()(&n, 7.5);
    printf("%d %g %g\n", n, same(choose(0))(4), apply(choose(1), 4));
    printf("%d %d %d\n", choose(1) == twice, choose(0) == kept, choose(1) != twice);
    printf("%d %d %g %g\n", 1, 2, 0.5, choose(1)(choose(0)(3)));
    printf("%g %g %g\n", again(1)(3), early(1)(3), late(1)(3));
}

static real *const fixed(int k) { return choose(k); }

int main(void) {
    real *const constant = choose(1);
    calls();
    printf("%g %g\n", fixed(1)(3), constant(4));
    printf("%d\n", (int)sizeof choose(1));
    return choose(0)(3) != 9;
}

static real *early(int k) { return choose(k); }
real *late(int k) { return choose(!k); }
