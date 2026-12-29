// covers: C99-7.12
/* A program that defines a function of <math.h> itself runs its own one; the C library does not. */
#include <math.h>
#include <stdio.h>

static const char *text = "erf(x) { log2f(x) { ' \" expm1(";
float log2f(float x);                              /* only declared: the library has it */
struct pair { double (*rint)(double); int erf; };  /* members are not functions */

static double twice(double x) { return 2 * x; }
static volatile double arg[10] = {0, 1, 2, 3, 4, 8, 27, 2.5, 3.5, 7}; /* read at run time: a compiler may know cbrt(8) */

/* C reserves these names, so clang may put an instruction for rint and fma in place of the call. */
#ifdef __clang__
#define CALLS __attribute__((no_builtin))
#else
#define CALLS
#endif

CALLS static double early(void) { return cbrt(arg[5]) + acosh(arg[1]); } /* called before they are defined: <math.h> declares them */

double cbrt(double x) { return x + 100; }          /* cbrtf still takes the root */
double acosh(double x)
{
    return x + 200;
}
float expf(float x) { return x + 300.0f; }
float powf(float x, float y) { return x * 10 + y; }
float hypotf(float x, float y) { return x - y; }
double rint(double x) { return x + 400; }          /* rintf and lrint still round */
double fma(double x, double y, double z) { return x + y + z; }

CALLS int main(void) {
    struct pair p = {twice, 7};
    double (*f)(double) = rint;
    float one = (float)arg[1], two = (float)arg[2], three = (float)arg[3], four = (float)arg[4];
    printf("%.1f %.1f %.1f %.1f %.1f %.1f %.1f\n", early(), cbrt(arg[6]), acosh(one), expf(one), powf(two, three), hypotf(four, one), rint(arg[7]));
    printf("%.1f %.1f %.1f %ld %.1f\n", cbrtf((float)arg[6]), acoshf(one), rintf((float)arg[7]), lrint(arg[8]), f(one));
    printf("%.1f %.1f %.1f %.1f\n", fma(one, two, three), fmaf(two, three, four), log2f((float)arg[5]), hypot(three, four));
    printf("%.1f %d %s\n", p.rint(four), p.erf, text);
    return 0;
}
