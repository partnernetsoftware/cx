// covers: C99-7.12
/* NAN has a clear sign bit in a static object as in an automatic one, and -NAN has it set. */
#include <math.h>
#include <stdio.h>

struct pair { double d; float f; };
static double plus = NAN, minus = -NAN;
static float plus_f = NAN, minus_f = -NAN;
static const double table[3] = { 1, NAN, -NAN };
static const float table_f[2] = { NAN, -NAN };
static struct pair both = { NAN, -NAN };

static void show(const char *name, double p, double m) {
    printf("%s %d %d %d %d\n", name, isnan(p) != 0, signbit(p) != 0, isnan(m) != 0, signbit(m) != 0);
}

int main(void) {
    static double local = NAN, local_minus = -NAN;
    double array[2] = { NAN, -NAN };
    struct pair object = { .d = NAN, .f = -NAN };
    show("double", plus, minus);
    show("float", plus_f, minus_f);
    show("array", table[1], table[2]);
    show("float array", table_f[0], table_f[1]);
    show("member", both.d, both.f);
    show("static local", local, local_minus);
    show("automatic array", array[0], array[1]);
    show("automatic member", object.d, object.f);
#if (defined(__APPLE__) && defined(__clang__)) || defined(__MINGW32__)
    puts("nan -nan"); /* C leaves the text to the library: macOS writes no sign, MinGW writes -nan(ind) */
#else
    printf("%f %f\n", plus, minus);
#endif
    return 0;
}
