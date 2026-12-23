/* Functions declared with extern or inside a block and defined later (or in the C library): each argument is
 * converted to its parameter type and a float or double result keeps its type (C99 6.5.2.2p7). */
#include <stdarg.h>
#include <stdio.h>
extern double sqrt(double);
extern double fabs(double);
struct S { int a, b; };
typedef double DF(double);
typedef float FF(float);
typedef double *DP(double);
typedef float fl;
typedef int CB(int);
enum E { E0, E1 };
extern double half(double);
extern double halff(float);
extern double mixed(int, struct S, double, const char *, float, int (*)(int), _Bool);
extern DF tripled;
extern FF halved;
extern DP stored;
extern fl scaled(fl);
extern float twice(float);
extern float quarter(int);
extern float *address(void);
extern float unprototyped();
extern int truth(_Bool);
extern int byte(unsigned char);
extern int wide(unsigned long long);
extern int sum(int, double, ...);
extern int hooks(CB *, double, void (*)(void), double, enum E, int[3], float);
extern unsigned char narrow(double, ...);
static double cell = 6.5;
static float fcell = 1.25f;
static int plus1(int x) { return x + 1; }
static void nothing(void) {}

int main(void) {
    struct S s = {1, 2};
    float f = 2.5f;
    double d = 3.75;
    int i = 9, a[3] = {1, 2, 3};
    printf("%g %g %g\n", sqrt(16), sqrt(d), fabs(-3));
    printf("%g %g %g %g %g %g\n", half(i), half(f), half(d), halff(i), halff(f), halff(d));
    printf("%g %g\n", mixed(d, s, i, "A", d, plus1, 256), mixed(i, s, f, "B", i, plus1, 0));
    printf("%g %g %g %g %g\n", tripled(i), halved(3), *stored(3), scaled(5), unprototyped());
    printf("%d %d %d %d %d\n", truth(256), truth(d), truth(0), byte(300), wide(d));
    printf("%d %d %d\n", sum(d, i, 1.5, 7), hooks(plus1, i, nothing, i, E1, a, i), narrow(i, 1.5));
    printf("%g %g %g %d %d\n", twice(i), *address(), twice(1.5f) + 1, (int)twice(f), twice(f) > twice(1));
    float total = 0;
    for (int k = 0; k < 3; k++) total += scaled(k) * quarter(k);
    printf("%g\n", total);
    {
        double later(double);
        extern double pair(float, int);
        int flag(_Bool);
        extern float tenth(float);
        float unprototyped();
        double x = later(i), y = tenth(i);
        printf("%g %g %g %d %g %g %g\n", x, later(f), pair(d, d), flag(512), y, (double)tenth(5), unprototyped() + x);
        {
            int later = 3;
            printf("%d\n", later);
        }
        double (*p)(double) = later;
        printf("%g %g\n", p(i), later(7));
    }
    {
        double half(double);
        double half(double x);
        extern float twice(float);
        DF tripled, later;
        FF halved, *p = halved;
        printf("%g %g %g %g %g %g\n", half(i), twice(d), tripled(i), later(i), halved(i), p(i));
    }
    return 0;
}

double half(double x) { return x / 2; }
double halff(float x) { return x / 2; }
double mixed(int a, struct S s, double x, const char *t, float y, int (*c)(int), _Bool b) {
    return a * 1000 + s.b * 100 + x * 10 + *t + y + c(b);
}
double tripled(double x) { return x * 3; }
float halved(float x) { return x / 2; }
double *stored(double x) { cell = x * 2; return &cell; }
fl scaled(fl x) { return x * 1.5f; }
float twice(float x) { return x * 2; }
float quarter(int i) { return i * .25f; }
float *address(void) { return &fcell; }
float unprototyped() { return 7.5f; }
int truth(_Bool b) { return b; }
int byte(unsigned char c) { return c; }
int wide(unsigned long long u) { return u; }
int sum(int a, double x, ...) {
    va_list ap;
    va_start(ap, x);
    double y = va_arg(ap, double);
    int z = va_arg(ap, int);
    va_end(ap);
    return a * 100 + x * 10 + y * 2 + z;
}
int hooks(CB *c, double a, void (*v)(void), double b, enum E e, int n[3], float f) {
    v();
    return c(a) + b * 2 + e * 100 + n[2] * 1000 + f * 10000;
}
unsigned char narrow(double d, ...) { return d * 20; }
double later(double x) { return x / 4; }
double pair(float x, int y) { return x + y; }
int flag(_Bool b) { return b; }
float tenth(float x) { return x / 10; }
