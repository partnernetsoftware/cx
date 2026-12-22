#include <stdio.h>

/* The declared type of an operand decides its value wherever it is read: a float static that is stepped, a 64-bit
 * unsigned parameter, member or element that becomes floating, a result narrower than what is returned, and a
 * narrow parameter as the right operand or after an assignment. */

typedef unsigned long long U64;
typedef long long I64;

static float sf = 4;
static double sd = 4;
float gf = 4;
static void steps(void) {
    float *p = &gf;
    sf++; sd++; gf--;
    printf("steps %g %g %g", sf, sd, gf);
    ++sf; --sd; (*p)++;
    printf(" %g %g %g", sf, sd, gf);
    float old = sf--;
    printf(" %g %g\n", old, sf);
}

struct S { U64 a; float f; };
static const double half = 0.5;
static double from_param(U64 a) { return (double)a; }
static double from_param_implicit(U64 a) { return a; }
static float to_float(U64 a) { return a; }
static double from_member(struct S s) { return s.a; }
static double from_arrow(struct S *s) { return s->a; }
static double from_pointer(U64 *p) { return *p; }
static double product(double d, U64 a) { return 1 + d * a; }
static int above(U64 a) { return a > half; }
static int below(U64 a, double d) { return d < a; }
static void unsigned_sources(void) {
    struct S s = {18446744073709551615ULL, 1};
    U64 array[2] = {1, 9223372036854775808ULL};
    double d = s.a;
    printf("u64 %g %g %g %g %g", from_param(s.a), from_param_implicit(s.a), to_float(s.a), from_member(s), from_arrow(&s));
    printf(" %g %g %g %g %d %d\n", from_pointer(array + 1), d, (double)array[1], product(1, s.a), above(s.a), below(s.a, 1.5));
    printf("small %g %g %g %d\n", from_param(7), from_member((struct S){9, 0}), product(2, 3), above(0));
}

static U64 wide = 4294967297ULL;
static unsigned as_unsigned(void) { return wide; }
static unsigned param_as_unsigned(U64 a) { return a + 1; }
static unsigned char as_byte(unsigned a) { return a; }
static _Bool as_bool(U64 a) { return a; }
static void results(void) {
    U64 a = as_unsigned(), b = param_as_unsigned(wide);
    printf("result %llu %llu %d %d %d\n", a, b, (I64)as_unsigned() + 1 == 2, as_byte(511), as_bool(wide << 1));
}

static int right_add(unsigned char p) { return 3 + p; }
static int right_sub(unsigned short p) { return 3 - p; }
static int right_less(unsigned short p) { return 1 > p; }
static int right_local(unsigned char p) { int i = 3; return i + p; }
static void right_operands(void) {
    printf("right %d %d %d %d\n", right_add(256), right_sub(65537), right_less(65535), right_local(257));
}

static int assign_negative(signed char p) { p = -1; return p + p; }
static int step_bool(_Bool p) { p++; return p; }
static int assign_byte(unsigned char p, int q) { return p = q; }
static I64 assign_unsigned(unsigned p, U64 q) { p = q; return p; }
static int step_byte(unsigned char p) { p++; return p + 0; }
static void assignments(void) {
    printf("assign %d %d %d %lld %d\n", assign_negative(1), step_bool(1), assign_byte(1, 300), assign_unsigned(1, wide), step_byte(255));
}

int main(void) {
    steps();
    unsigned_sources();
    results();
    right_operands();
    assignments();
    return 0;
}
