/* Arguments convert to the parameter types in calls through struct members that
 * return void and through pointers to variadic functions. */
#include <stdarg.h>
#include <stdio.h>
struct Rec { long a, b, c; };
struct Ops {
    void (*set)(double);
    void (*trunc)(int, float);
    void (*rec)(struct Rec, double, const char *);
    void (*none)(void);
    void (*any)(float, int, ...);
};
static double last;
static void set(double v) { last = v; }
static void trunc_to(int v, float f) { printf("%d %.2f\n", v, f); }
static void rec(struct Rec r, double d, const char *s) { printf("%ld %.2f %s\n", r.c, d, s); }
static void none(void) { printf("none\n"); }
static void any(float f, int n, ...) {
    va_list ap;
    int i;
    double sum = f;
    va_start(ap, n);
    for (i = 0; i < n; i++) sum = sum * 2 + va_arg(ap, double);
    va_end(ap);
    printf("%.2f %d\n", sum, n);
}
static double first(double a, ...) {
    va_list ap;
    int k;
    va_start(ap, a);
    k = va_arg(ap, int);
    va_end(ap);
    return a + k;
}
static double (*global)(double, ...) = first;
static double through(double (*cb)(double, ...), int i) { return cb(i, 1); }
int main(void) {
    struct Ops ops = { set, trunc_to, rec, none, any }, *p = &ops;
    struct Rec r = { 1, 2, 3 };
    double (*local)(double, ...) = first;
    void (*named)(float, int, ...) = any;
    int i = 7;
    double d = 3.75;
    p->set(2);
    printf("%.2f\n", last);
    ops.set(i);
    printf("%.2f\n", last);
    (p->set)(i + 1);
    printf("%.2f\n", last);
    p->trunc((int)d, (float)i);
    p->rec(r, i, "rec");
    p->none();
    p->any(1.5f, 2, d, 4.0);
    p->any((float)i, 4, 1.0, 2.0, 3.0, 4.0);
    named(1.5f, 1, d);
    named((float)i, 0);
    printf("%.2f %.2f %.2f %.2f\n", local(3, 1), local(i, 1), global(i, 2), through(first, i));
    return 0;
}
