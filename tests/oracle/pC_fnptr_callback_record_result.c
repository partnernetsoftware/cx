#include <stdio.h>

/* A function pointer whose parameter is itself a function pointer, named by a
 * typedef and returning a struct, called with a plain function name. */

struct FI { float a; int b; };
typedef struct FI (*Make)(float, int);
typedef double (*Take)(Make);

static struct FI make(float a, int b) { struct FI r = {a * 2, b * 2}; return r; }
static double take(Make f) { struct FI r = f(1.5f, 2); return r.a * 10 + r.b; }

int main(void) {
    Take t = take;
    Make m = make;
    printf("%g %g\n", t(make), t(m));
    return 0;
}
