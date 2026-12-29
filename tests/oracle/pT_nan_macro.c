/* NAN has no sign wherever it stands.  It is no quotient: 0.0 / 0.0 has at run time the sign that the processor gives
 * it, which is set on x86_64 and clear on arm64.
 * INFINITY and NAN have the type float (C99 7.12p4), HUGE_VAL has double. */
#include <math.h>
#include <stdio.h>

static double file_double = NAN, file_minus = -NAN, file_sum = NAN + 1;
static float file_float = NAN;
static struct { int n; float f; double d[2]; } record = { 1, NAN, { NAN, -NAN } };

static double file_infinity = INFINITY, file_below = -INFINITY, file_huge = HUGE_VAL;
static float file_infinity_float = INFINITY;

static double give(void) { return NAN; }
static float give_float(void) { return NAN; }

static void show(const char *name, double v) { printf("%s %d %d\n", name, v != v, !!signbit(v)); }

int main(void) {
    volatile double zero = 0.0;
    double a = NAN, minus = -NAN, sum = NAN + 1, list[2] = { NAN, -NAN };
    float f = NAN;
    long double wide = NAN;
    show("file double", file_double);
    show("file minus", file_minus);
    show("file sum", file_sum);
    show("file float", file_float);
    show("record float", record.f);
    show("record double", record.d[0]);
    show("record minus", record.d[1]);
    show("local double", a);
    show("local minus", minus);
    show("local sum", sum);
    show("local float", f);
    show("local wide", (double)wide);
    show("list", list[0]);
    show("list minus", list[1]);
    show("argument", NAN);
    show("returned", give());
    show("returned float", give_float());
    show("chosen", zero ? 1.0 : NAN);
    a = 2;
    a = NAN;
    show("assigned", a);
#ifdef _WIN32 /* the reference of win/arm64 has either sign here, by the machine it runs on */
    double quotient = zero / zero;
    printf("quotient %d\n", quotient != quotient);
#else
    show("quotient", zero / zero);
#endif
#ifdef __linux__
    show("quotient of constants", 0.0 / 0.0);
#endif
    float up = INFINITY;
    double below = -INFINITY, most = HUGE_VAL;
    printf("file %d %d %d %d\n", file_infinity > 1.7e308, file_below < -1.7e308, file_huge > 1.7e308, file_infinity_float > 3.4e38f);
    printf("local %d %d %d %d\n", up > 3.4e38f, below < -1.7e308, most > 1.7e308, INFINITY == HUGE_VAL);
    printf("huge %d\n", 1.0 / zero == INFINITY);
    printf("%d %d\n", (int)sizeof NAN, (int)sizeof(NAN + 1.0));
    printf("%d %d %d\n", (int)sizeof INFINITY, (int)sizeof HUGE_VAL, (int)sizeof(INFINITY * 2));
    return 0;
}
