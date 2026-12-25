#include <stdarg.h>
#include <stdio.h>
/* one place calls fixed and variadic targets that a function has picked, in either order */
static int fixed(const char *s, int a, int b) { return printf("%s %d %d\n", s, a, b); }
static double real(double a, float b, int c) { return a / 2 + b + c * 100; }
static int several(const char *s, ...) {
    va_list ap;
    va_start(ap, s);
    printf("%s", s);
    for (; *s; s++) {
        if (*s == 'f') printf(" %g", va_arg(ap, double));
        else printf(" %d", va_arg(ap, int));
    }
    va_end(ap);
    return printf("\n");
}
static int tagged(const char *s, ...) {
    va_list ap;
    int a;
    va_start(ap, s);
    a = va_arg(ap, int);
    printf("%s %d %g\n", s, a, va_arg(ap, double));
    va_end(ap);
    return a;
}
typedef int (*fixed_ptr)(const char *, int, int);
typedef double (*real_ptr)(double, float, int);
typedef int (*several_ptr)(const char *, ...);
static fixed_ptr pick_fixed(int n) { return n ? fixed : 0; }
static real_ptr pick_real(int n) { return n ? real : 0; }
static several_ptr pick_several(int n) { return n ? several : tagged; }

typedef several_ptr (*pick_several_ptr)(int);
typedef real_ptr (*pick_real_ptr)(int);
struct picks { pick_several_ptr v; pick_real_ptr r; };

/* the picking function itself comes from a member, an array or a pointer */
static void stored(void) {
    struct picks p = {pick_several, pick_real}, *pp = &p;
    pick_several_ptr row[2] = {pick_several, pick_several}, one = pick_several;
    real_ptr r = p.r(1);
    several_ptr a = pp->v(1), b = row[1](0), c = one(1);
    printf("%g\n", r(3, 1, 2));
    a("dfd", 1, 2.5, 3);
    printf("%g\n", (*r)(5, 1, 2));
    b("pk", 5, 6.5);
    c("fd", 4.5, 6);
}

static void order(int n) {
    if (n) {
        pick_fixed(1)("pk", 5, 6);
        pick_several(1)("dfd", 1, 2.5, 3);
        printf("%g\n", pick_real(1)(3, 1, 2));
        pick_several(0)("pk", 5, 6.5);
        (*pick_fixed(1))("pk", 7, 8);
        (*pick_several(1))("fd", 4.5, 6);
        printf("%g\n", (*pick_real(1))(5, 1, 2));
        (*pick_several(0))("pk", 5, 6.0);
    } else {
        pick_several(0)("pk", 5, 6.0);
        printf("%g\n", pick_real(1)(3, 1, 2));
        pick_several(1)("dfd", 1, 2.5, 3);
        pick_fixed(1)("pk", 5, 6);
        printf("%g\n", (*pick_real(1))(5, 1, 2));
        (*pick_several(1))("ddddddddddf", 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 1.5);
        (*pick_fixed(1))("pk", 7, 8);
    }
}
int main(void) {
    order(1);
    order(0);
    order(1);
    stored();
    return 0;
}
