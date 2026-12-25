/* spec: C99-7.12
 * Objects and functions of the program with the names of float functions, declared with brackets or by a list. */
#include <math.h>
#include <stdio.h>
#ifndef __cx__ /* the headers of the reference compiler do not allow them */
#define sinf own_sinf
#define cosf own_cosf
#define tanf own_tanf
#define expf own_expf
#define logf own_logf
#define powf own_powf
#define fmaxf own_fmaxf
#endif

float (*sinf)(float sinf) = ceilf;
static float cosf(float x) { return x + 100; }
float tanf[2] = {1, 2};
struct { int a; } expf = {5};
int first[2] = {0, 1}, logf = 6;
typedef int powf;
static float fmaxf(float x);
static float early(float x) { return fmaxf(x); }
static float fmaxf(float x) { return x + 200; }

static float use(float (*f)(float), float x) { return f(x); }

int main(void) {
    float x = 1.5f;
    printf("%g %g %g %d %d\n", (double)sinf(x), (double)cosf(x), (double)tanf[1], expf.a, logf + first[1]);
    printf("%d %g %g\n", (int)sizeof(powf), (double)early(x), (double)floorf(x));
    printf("%g\n", (double)use(sinf, x));
    return 0;
}
