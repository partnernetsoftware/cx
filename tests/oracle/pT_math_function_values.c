// covers: C99-7.12
/* A function of <math.h> used as a value: assigned, compared, passed, returned, in a table, called through
   parentheses; and the same spellings as other things of the program, which stay what they are. */
#include <math.h>
#include <stddef.h>
#include <stdio.h>

typedef double (*unary)(double);
typedef double (*binary)(double, double);

static const struct { const char *name; unary f; } one[] = {
    {"sin", sin}, {"cos", cos}, {"tan", tan}, {"asin", asin}, {"acos", acos}, {"atan", atan},
    {"sinh", sinh}, {"cosh", cosh}, {"tanh", tanh}, {"exp", exp}, {"log", log}, {"log10", log10},
    {"fabs", fabs}, {"sqrt", sqrt}, {"ceil", ceil}, {"floor", floor}, {"round", round}, {"trunc", trunc},
    {"cbrt", &cbrt}, {"exp2", &exp2}, {"log2", &log2}, {"erf", erf}, {"tgamma", tgamma}
};
static const struct { const char *name; binary f; } two[] = {
    {"atan2", atan2}, {"pow", pow}, {"fmod", fmod}, {"copysign", copysign}, {"fmax", fmax}, {"fmin", fmin}, {"hypot", hypot}
};

struct log { int sin; double log; };
enum { round_up = 3 };
#define CHOOSE(c) ((c) ? sin : cos)

static double apply(unary f, double x) { return f(x); }
static unary pick(int c) { return c ? exp : log; }
static double shadow(double log, int sin) { return log + sin; }
static int label(int n) {
    int count = 0;
exp:
    if (count < n) { count++; goto exp; }
    return count;
}
/* a label after else, do and a closing parenthesis */
static int labels(int n) {
    int count = 0;
    if (n > 100) count = 1; else exp: count += 2;
    if (count < n) goto exp;
    do sin: count++; while (count < 2 * n);
    if (count < 3 * n) goto sin;
    if (count) cos: count += 3;
    if (count < 4 * n) goto cos;
    while (count < 5 * n) tan: count += 5;
    if (count < 6 * n) goto tan;
    for (; count < 7 * n; count++) log: count += 7;
    if (count < 8 * n) goto log;
    switch (n) { case 3: pow: count++; }
    if (count < 9 * n) goto pow;
    return count;
}
/* the same spelling before a colon that is no label */
static unary choose(int a, int b) { return a ? b ? sin : cos : (b) ? (unary)exp : log; }
struct bits { unsigned floor : 3, ceil : 4; };
struct place { int a, log; struct { int cos; double exp; } sin; double tan[3]; };
double floorf_like(double (*floor)(double), double x) { return floor(x); }

int main(void) {
    for (int i = 0; i < (int)(sizeof one / sizeof *one); i++) printf("%s %.12g\n", one[i].name, one[i].f(0.625));
    for (int i = 0; i < (int)(sizeof two / sizeof *two); i++) printf("%s %.12g\n", two[i].name, two[i].f(2.5, -1.5));

    unary f = sin;
    printf("same %d %d %d\n", f == sin, f == cos, f == CHOOSE(1));
    printf("choose %.12g %.12g\n", CHOOSE(1)(0.5), CHOOSE(0)(0.5));
    printf("parentheses %.12g %.12g %.12g\n", (sin)(0.5), (*cos)(0.5), (&tan)(0.5));
    printf("pick %.12g %.12g\n", pick(1)(0.5), pick(0)(0.5));
    printf("apply %.12g %.12g\n", apply(round, 2.5), apply((unary)ceil, 2.25));

    float (*root)(float) = sqrtf;
    double (*scale)(double, int) = ldexp;
    double (*split)(double, int *) = frexp;
    double (*parts)(double, double *) = modf;
    int e = 0;
    double whole = 0;
    double m = split(10.0, &e), r = parts(-3.75, &whole);
    printf("others %.6g %.12g %.12g %d %.12g %.12g\n", (double)root(2.0f), scale(0.75, 4), m, e, r, whole);

    struct bits bits = { 5, 9 };
    printf("labels %d %d %u %u\n", labels(3), labels(5), bits.floor, bits.ceil);
    printf("nested %.12g %.12g %.12g %.12g\n", choose(1, 1)(0.5), choose(1, 0)(0.5), choose(0, 1)(0.5), choose(0, 0)(0.5));

    printf("offsetof %d %d %d %d %d\n", (int)offsetof(struct place, log), (int)offsetof(struct place, sin),
           (int)offsetof(struct place, sin.exp), (int)offsetof(struct place, tan[2]),
           (int)offsetof(struct place, sin.cos));
    struct log log = { .sin = 4, .log = 0.25 }, *p = &log;
    double cos = 7.0, tan[2] = { 1.0, 2.0 };
    printf("names %d %.12g %.12g %.12g %.12g\n", p->sin, p->log, cos, tan[1], shadow(1.5, 2));
    {
        extern double sinh(double);
        unary g = sinh;
        printf("label %d %d %.12g %.12g\n", label(3), round_up, floorf_like(trunc, -2.5), g(0.5));
    }
    return 0;
}
