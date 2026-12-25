/* spec: C99-7.12
 * A program with <math.h> and names of its own like those of the float functions keeps them. */
#ifdef __cx__ /* the headers of the reference compiler do not allow it here */
#define tanf(x) ((x) + 40)
#endif
#include <math.h>
#include <stdio.h>
#undef tanf
#define tanf(x) ((x) + 40)
#undef truncf
#define truncf(x) ((x) + 50)

#ifndef __cx__
/* A program that defines a library function itself has no defined behavior (C99 7.1.3), and clang for arm64 emits an
 * instruction for a direct call of floorf.  cx keeps the function of the program.  Under names of their own the
 * functions are defined for the reference compiler as well, and it must print the same. */
#define floorf own_floorf
#define powf own_powf
#define hypotf own_hypotf
#endif

struct parts { float cosf, expf; };
float floorf(float x) { return x + 100; }
float powf(float x, float y);
float hypotf(float x, float y);
static float early(float x) { return hypotf(x, 1); }
float hypotf(float x, float y) { return x + y + 300; }
float powf(float x, float y) { return x + y + 200; }
float (*used)(float) = floorf;

int main(void) {
    struct parts p = {2, 3};
    float logf = 4, sinf = 5, x = p.cosf - 1; /* no constant for the reference compiler to fold */
    printf("%g %g %g\n", (double)floorf(x), (double)powf(x, p.cosf), (double)used(3));
    printf("%g\n", (double)early(x));
    printf("%g %g %g %g %g %g\n", (double)p.cosf, (double)p.expf, (double)logf, (double)sinf, (double)tanf(1), (double)truncf(1));
    printf("%g\n", (double)ceilf(1.5f));
    return 0;
}
