/* C99 6.6p9: the address of a function is an address constant, also of a function that is only declared so far or that
 * the library defines, with & or without, in an initializer of any pointer, member or array. */
#include <math.h>
#include <stdio.h>

typedef double (*unary)(double);
struct entry { const char *name; double (*f)(double); int n; };
union either { double (*f)(double); long bits; };

double later(double);
extern int count(int, ...);
static double twice(double x) { return x * 2; }
static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }
static float half(float x) { return x / 2; }

double (*one)(double) = &sin;
double (*open_table[])(double) = {sin, &cos, later, twice};
static double (*sparse[6])(double) = {[1 ... 2] = exp, floor, [5] = &later,};
static double (*const fixed[])(double) = {sqrt, fabs};
static double (*powers[])(double, double) = {pow, &pow};
static int (*const ops[])(int, int) = {add, sub};
static float (*halves[2])(float) = {half};
static const struct entry entries[] = {{"tan", tan, 1}, {"later", &later, 2}, {.n = 3, .f = ceil, .name = "ceil"}};
static double (*tentative[2])(double);
static double call_tentative(int i, double x) { return tentative[i](x); }
static double (*tentative[2])(double) = {log, log10};

static double apply(double (*f)(double), double x) { return f(x); }

static void file_scope(void) {
    printf("%.3f %d\n", one(0.5), one == sin);
    for (unsigned i = 0; i < sizeof open_table / sizeof open_table[0]; i++) printf("%.3f ", open_table[i](0.5));
    printf("%d %d %.3f %.3f %.3f\n", !sparse[0], !sparse[4], sparse[2](1), sparse[3](2.5), sparse[5](1));
    printf("%.3f %.3f %.3f %.3f\n", fixed[0](16), fixed[1](-2.5), powers[0](2, 10), powers[1](3, 2));
    printf("%d %d %.3f %d\n", ops[0](7, 3), ops[1](7, 3), (double)halves[0](3), !halves[1]);
    for (int i = 0; i < 3; i++) printf("%s %.3f %d\n", entries[i].name, entries[i].f(0.5), entries[i].n);
    printf("%.3f %.3f\n", call_tentative(0, 10), call_tentative(1, 1000));
    open_table[0] = floor;
    printf("%.3f\n", open_table[0](1.5));
}

static void block_scope(void) {
    static double (*g)(double) = sin;
    static double (*h)(double) = &later;
    static unary by_name = cos;
    static struct entry e = {"round", round, 4};
    static union either u = {atan};
    static double (*table[])(double) = {asin, &acos};
    static int (*variadic)(int, ...) = count;
    double (*local)(double) = &sinh;
    double (*const constant)(double) = cosh;
    double (*const list[])(double) = {tanh, [2] = &log, twice};
    struct entry v = {"fabs", &fabs, 5};
    printf("%.3f %.3f %.3f %.3f %d\n", g(0.5), h(0.5), by_name(0.5), e.f(2.5), e.n);
    printf("%.3f %.3f %.3f %d\n", u.f(1), table[0](0.5), table[1](0.5), variadic(3, 1, 2, 3));
    printf("%.3f %.3f %.3f %d %.3f %.3f\n", local(1), constant(1), list[0](1), !list[1], list[2](1), list[3](4));
    printf("%d %d %.3f\n", (int)(sizeof table / sizeof table[0]), (int)(sizeof list / sizeof list[0]), v.f(-1));
    g = &cos;
    table[1] = h;
    printf("%.3f %.3f\n", g(0.5), table[1](0.5));
}

int main(void) {
    file_scope();
    block_scope();
    printf("%.3f %.3f %.3f\n", apply(&sin, 0.5), (&sqrt)(16), (&pow)(2, 3));
    printf("%d %d %d\n", _Generic(&sin, double (*)(double): 1, default: 0),
           _Generic(&pow, double (*)(double): 1, double (*)(double, double): 2, default: 0),
           _Generic(ops[0], int (*)(int): 1, int (*)(int, int): 2, default: 0));
    return 0;
}

double later(double x) { return x * 4; }

int count(int n, ...) { return n; }
