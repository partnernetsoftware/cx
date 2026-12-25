/* A declaration with () keeps the parameter types of the prototype before it or after it: the call converts
   (C99 6.2.7p3-4, 6.7.5.3p15). */
#include <stdio.h>
#if defined(__clang__)
#pragma clang diagnostic ignored "-Wunknown-warning-option"
#pragma clang diagnostic ignored "-Wdeprecated-non-prototype" /* () is what this program is about */
#pragma clang diagnostic ignored "-Wliteral-conversion"
#endif

struct pair { int a; double b; };

/* T name(double); T name(); for each class of result, and the other order */
double r_double(double);
double r_double();
float r_float(double);
float r_float();
long r_long(double);
long r_long();
short r_short(double);
short r_short();
_Bool r_bool(double);
_Bool r_bool();
const char *r_pointer(double);
const char *r_pointer();
struct pair r_record(double);
struct pair r_record();
void r_void(double);
void r_void();
double other_order();
double other_order(double);

/* linkage */
extern double e_empty(double);
double e_empty();
static double s_empty(double);
static double s_empty();
static double s_extern(double);
extern double s_extern();
double three(double);
double three();
double three(double);
double named(int count, double scale, long shift);
double named();
typedef double Unary(double);
Unary aliased;
double aliased();
static double defined(double x) { return x / 2; }
static double defined();

/* integers and a pointer */
double wide(long, unsigned long, int, char *);
double wide();
double many(double, long, double, long, double, long, double, long, double);
double many();
double in_block(double);

static double seen;

static double after_block(void) { extern double in_block(); return in_block(3); }
static double plain_block(void) { double in_block(); return in_block(5) + in_block('a'); }
static double both_block(void) { double r_double(double); double r_double(); return r_double(9); }

int main(void) {
    int minus = -1;
    double (*p)(double) = r_double;
    printf("%g %g %ld %d\n", r_double(3), (double)r_float(3), r_long(3), r_short(3));
    printf("%d %s %g\n", r_bool(3), r_pointer(1), r_record(3).b);
    r_void(3);
    printf("%g %g %g\n", seen, other_order(3), p(3));
    printf("%g %g %g %g\n", e_empty(3), s_empty(3), s_extern(3), three(3));
    printf("%g %g %g\n", named(1.9, 2, 3.7), aliased(3), defined(3));
    printf("%g %g\n", wide(minus, minus, 2.75, 0), many(1, minus, 3, 4.5, 5, 6, 7, 8.5, 'a'));
    printf("%g %g %g\n", after_block(), plain_block(), both_block());
    return 0;
}

double r_double(double x) { return x / 2; }
float r_float(double x) { return (float)(x / 4); }
long r_long(double x) { return (long)(x * 10); }
short r_short(double x) { return (short)(x * 20); }
_Bool r_bool(double x) { return x == 3; }
const char *r_pointer(double x) { static const char letters[] = "text"; return letters + (int)x; }
struct pair r_record(double x) { struct pair p; p.a = 1; p.b = x / 8; return p; }
void r_void(double x) { seen = x; }
double other_order(double x) { return x / 2; }
double e_empty(double x) { return x / 2; }
static double s_empty(double x) { return x / 4; }
static double s_extern(double x) { return x / 8; }
double three(double x) { return x / 16; }
double named(int count, double scale, long shift) { return count * 100 + scale * 10 + (double)shift; }
double aliased(double x) { return x + 0.5; }
double wide(long a, unsigned long b, int c, char *d) { return (a == -1) + 2 * (b == ~0UL) + 4 * (c == 2) + 8 * (d == 0); }
double many(double a, long b, double c, long d, double e, long f, double g, long h, double i) {
    return a + 10 * (double)b + c + (double)d + e + (double)f + g + (double)h + i;
}
double in_block(double x) { return x / 2; }
