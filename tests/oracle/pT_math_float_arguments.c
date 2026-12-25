/* A direct call of a float function that the program declares itself converts its arguments to float, as a call through a pointer does.
 * The direct calls come first: a function whose address was taken before is called in another way. */
#include <stdio.h>
float sinf(float);
float cosf(float);
float tanf(float);
float expf(float);
float logf(float);
float floorf(float);
float ceilf(float);
float roundf(float);
float truncf(float);
float sqrtf(float);
float fabsf(float);
float powf(float, float);
float fmaxf(float, float);
float fminf(float, float);
float fmodf(float, float);
float hypotf(float, float);
float atan2f(float, float);

#define ONE(x) A(sinf, x) A(cosf, x) A(tanf, x) A(expf, x) A(logf, x) A(floorf, x) A(ceilf, x) A(roundf, x) A(truncf, x) A(sqrtf, x) A(fabsf, x)
#define TWO(x, y) B(powf, x, y) B(fmaxf, x, y) B(fminf, x, y) B(fmodf, x, y) B(hypotf, x, y) B(atan2f, x, y)
#define ALL ONE(below) ONE(tenth) ONE(i) ONE(l) ONE(u) TWO(large, two) TWO(two, large) TWO(below, tenth) TWO(i, two) TWO(two, l) TWO(u, i)

static volatile double below = 0.999999999, large = 16777217.0, two = 2.0, tenth = 0.1;
static volatile int i = 16777217;
static volatile long l = 16777217;
static volatile unsigned u = 4294967295u;
static float result[100];
static int count;

static void direct(void) {
#define A(f, x) result[count++] = f(x);
#define B(f, x, y) result[count++] = f(x, y);
    ALL
#undef A
#undef B
}

static void through_pointers(void) {
    int k = 0;
#define A(f, x) { float (*volatile p)(float) = f; if (result[k++] != p(x)) printf("%s(%s)\n", #f, #x); }
#define B(f, x, y) { float (*volatile p)(float, float) = f; if (result[k++] != p(x, y)) printf("%s(%s, %s)\n", #f, #x, #y); }
    ALL
    printf("%d of %d\n", k, count);
}

int main(void) {
    printf("%g %g %g\n", floorf(below), ceilf(1 + 1e-9 * two), truncf(-below));
    printf("%g %g %g\n", fmodf(large, two), fmodf(i, two), fmodf(two, below));
    printf("%.9g %.9g %.9g\n", fmaxf(tenth, 0), fminf(large, l), fabsf(u));
    direct();
    through_pointers();
    return 0;
}
