/* C99 6.5.2.2: a long double result through a pointer, from strtold and from functions with a body, in one program. */
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
static long double half(long double x) { return x / 2; }
static long double big(int n) { long double a[400]; for (int i = 0; i < 400; i++) a[i] = i; return a[n] + 0.25L; }
static long double vla(int n) { long double a[n]; for (int i = 0; i < n; i++) a[i] = i; return a[n - 1]; }
static long double none(void) { return 1.0L / 3; }
static long double rec(int n) { return n ? rec(n - 1) + n : 0.5L; }
struct S { long double (*f)(int); long double (*p)(const char *, char **); long double (*h)(long double); };
static void pr(const char *f, ...) { va_list a; va_start(a, f); vprintf(f, a); va_end(a); }
int main(void) {
    struct S s = {big, strtold, half}; char *e; const char *fm = "%.10Lf %d %s %La %.3f\n";
    long double (*q)(const char *, char **) = strtold, (*n)(void) = none;
    long double (*t[2])(int) = {vla, rec};
    printf("%.20Lg %.20Lg %.20Lg\n", s.f(300), s.p("1.1", &e), s.h(3.0L));
    printf("%.20Lg %.20Lg %.20Lg\n", q("2.7e10", 0) + n(), t[0](50), t[1](20) + t[0](7));
    printf(fm, half(1.1L), 7, "z", none(), 2.5);
    printf("%.20Lf %d\n", half(half(9)) + (n)() * s.h(q("8", 0)), (int)s.f(5));
    char b[99]; snprintf(b, sizeof b, fm, rec(3), 1, "k", 1.0L, 0.5); fputs(b, stdout);
    pr("%d %s %a %5.2f\n", 3, "v", 1.5, 2.25);
    return 0;
}
