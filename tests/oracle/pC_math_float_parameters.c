/* spec: C99-7.12
 * Parameters and members with the name of a float function of <math.h> do not hide it from the rest of the program. */
#include <math.h>
#include <stdio.h>

static float before(float x) { return sinf(x) + cosf(x) + tanf(x); }
int probe(int sinf);
int nested(int (*call)(float cosf), float (*other)(float tanf));
static int (*hook)(int expf, float logf);
typedef float (*Function)(float floorf);
Function pick(int ceilf);
struct record { float (*member)(float truncf); float fabsf; };
int row(int sqrtf[2], float powf);
int array(float fmaxf[], int k);
int first = 1, list[2] = {sizeof(float), 3};
int last(int fminf);
static float (*start)(float, float) = fmodf;
static float (*second)(float) = truncf;

int array(float fmaxf[], int k) { return k + (int)fmaxf[0]; }
int probe(int sinf) { return sinf + 1; }
int row(int sqrtf[2], float powf) { return sqrtf[1] + (int)powf; }
int last(int fminf) { return fminf * 2; }
static int add(int expf, float logf) { return expf + (int)logf; }
Function pick(int ceilf) { return ceilf ? floorf : fabsf; }
static int twice(float cosf) { return (int)(cosf * 2); }
int nested(int (*call)(float cosf), float (*other)(float tanf)) { return call(1.5f) + (int)other(2.5f); }

int main(void) {
    struct record r = {roundf, 4};
    Function f = ceilf;
    int pair[2] = {1, 2};
    float x = 2.25f;
    hook = add;
    printf("%.5g %.5g %.5g %.5g\n", (double)before(1), (double)sinf(1), (double)cosf(1), (double)tanf(1));
    printf("%d %d %d %d %d %d %d\n", probe(1), nested(twice, fabsf), hook(1, 2.5f), row(pair, 3), array(&x, 2), last(4), first + list[1]);
    printf("%g %g %g %g %g\n", (double)f(x), (double)r.member(x), (double)r.fabsf, (double)pick(1)(x), (double)pick(0)(-x));
    printf("%.5g %.5g %g %g %g\n", (double)expf(1), (double)logf(3), (double)floorf(x), (double)sqrtf(x), (double)powf(x, 2));
    printf("%g %g %g %g\n", (double)fmaxf(x, 1), (double)fminf(x, 1), (double)start(x, 2), (double)second(-x));
    return 0;
}
