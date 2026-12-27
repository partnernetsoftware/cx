/* Library functions, streams and functions of the program as operands of typeof, _Generic and sizeof. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
static double near = 1.9;
static int plus(int a, double b) { return a + (int)b; }
typedef __typeof__(plus) plus_fn;
static __typeof__(plus) later;
static int take(__typeof__(plus) *f, __typeof__(plus) g) { return f(near, 2) + g(2, 3) * 100; }
static int later(int a, double b) { return a * (int)b; }
struct h { __typeof__(plus) *f; plus_fn *g; };
int main(void) {
    __typeof__(plus) later, *p = plus;
    struct h s = {plus, later};
    printf("%d %d %d %d\n", take(plus, later), p(near, 3), s.f(near, 3), s.g(near + 1, 3));
    __typeof__(strtoll) *ll = strtoll;
    __typeof__(atoll) *al = atoll;
    __typeof__(&pow) pw = pow;
    __typeof__(ldexp) *ld = ldexp;
    __typeof__(mktime) *mk = mktime;
    __typeof__(memset) *ms = memset;
    char buf[8] = "";
    ms(buf, 64 + near, 2 + near);
    printf("%s %g %g %d\n", buf, pw(2, 10), ld(3, 3 + near), mk != 0);
    printf("%d %d %d\n", _Generic(ll("1", 0, 10), long long: 1, long: 2, default: 0), _Generic(al("1"), long long: 1, long: 2, default: 0), _Generic(strtol("1", 0, 10), long: 1, long long: 2, default: 0));
    printf("%d %d %d\n", _Generic(strtoll, long long (*)(const char *, char **, int): 1, default: 0), _Generic(plus, int (*)(int): 1, int (*)(int, double, int): 2, long (*)(int, double): 3, int (*)(int, double): 4, default: 0), _Generic(fputs, int (*)(const char *, FILE *): 1, default: 0));
    printf("%d %d\n", _Generic(plus, int (*)(const int, volatile double): 1, default: 0), _Generic(strlen, unsigned long (*)(char *): 1, unsigned long (*)(const char *): 2, default: 0));
    printf("%d %d %d\n", (int)sizeof(plus), (int)sizeof(*p), (int)sizeof(plus_fn));
    __typeof__(FILE *) f = stdout;
    __typeof__(f) g = f;
    printf("%d %d %d\n", _Generic(f, long *: 1, FILE *: 2, default: 0), _Generic(g, long *: 1, FILE *: 2, default: 0), _Generic(stdout, FILE *: 1, default: 0));
    fputs("done\n", g);
    return 0;
}
