/* _Generic tells float, double and int apart, for objects of every kind and for expressions. */
#include <stdio.h>
typedef double D;
typedef float F;
#define KIND(x) _Generic((x), char: 2, int: 3, long: 4, float: 6, double: 7, default: 8)
#define POINTER(x) _Generic((x), int *: 1, float *: 2, double *: 3, default: 6)
double g = 2.5;
float narrow = 1.5f;
int whole = 3;
D named = 3.5;
F named_narrow = 0.5f;
static double hidden;
extern float later_narrow;
struct M { float f; double d; } m;
float row[2];
float *to_float = row;
static float half(float x) { return x / 2; }
static double as_double(double x) { return x; }
static float as_float(float x) { return x; }
static long as_long(long x) { return x; }

int main(void) {
    static float kept;
    float f = 1;
    double d = 2;
    F *p = &f;
    D *q = &d;
    printf("%d %d %d %d %d\n", KIND(g), KIND(narrow), KIND(whole), KIND(named), KIND(named_narrow));
    printf("%d %d %d\n", KIND(hidden), KIND(kept), KIND(later_narrow));
    printf("%d %d %d %d\n", KIND(f), KIND(d), KIND(m.f), KIND(m.d));
    printf("%d %d %d %d\n", KIND(row[1]), KIND(*p), KIND(*q), KIND(half(f)));
    printf("%d %d %d %d\n", KIND(f + 1), KIND(narrow * narrow), KIND(f + d), KIND(-f));
    printf("%d %d %d\n", KIND(1.0), KIND((float)d), KIND((double)f));
    printf("%d %d %d\n", POINTER(p), POINTER(q), POINTER(to_float));
    printf("%d %d\n", _Generic(whole, float: 1, default: 2), _Generic(narrow, double: 1, default: 2));
    printf("%.2f\n", (double)_Generic(g, float: as_float, double: as_double, long: as_long)(g));
    printf("%.2f\n", (double)_Generic(narrow, float: as_float, double: as_double, long: as_long)(narrow));
    return 0;
}
float later_narrow = 3;
