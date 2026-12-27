#include <stdio.h>

/* An attribute behind the typedef name of an unnamed parameter in a prototype is not the name of a function
 * parameter: a call before the definition converts to the declared type. */
typedef double real;
typedef float single;
typedef _Bool flag;
typedef long word;
#define UNUSED __attribute__((unused))

static double scale(real UNUSED, int);
static double three(real UNUSED, const single UNUSED, int UNUSED);
static int bits(int, flag UNUSED, const flag UNUSED);
static word wide(word UNUSED, single __attribute__((__unused__)));

static void show(void) {
    int k = 7;
    printf("%g %g\n", scale(k, 1), three(k, 2, 1));
    printf("%d %ld\n", bits(1, 256, (float)k / 14), wide(k, k));
}

static double scale(real x, int k) { return x * 10 + k; }
static double three(real x, const single y, int k) { return x * 100 + y * 10 + k; }
static int bits(int k, flag a, const flag b) { return k * 100 + a * 10 + b; }
static word wide(word n, single x) { return n * 10 + (word)(x / 2); }

int main(void) { show(); return 0; }
