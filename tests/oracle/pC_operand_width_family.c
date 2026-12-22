#include <stdio.h>

/* The declared type of an operand decides its value wherever it is read: a float static that is stepped, a 64-bit
 * unsigned parameter, member or element that becomes floating, a result narrower than what is returned, and a
 * narrow parameter as the right operand or after an assignment. ++ and -- of a parameter step by one, whatever
 * name its type has. An int parameter that a compound assignment makes negative stays negative when it is widened. */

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
static int right_times(unsigned char p) { return 5 * p; }
static int right_equal(unsigned char p) { return 0 == p; }
static int right_unequal(signed char p) { return 7 != p; }
static int right_or(unsigned char p) { return 1024 | p; }
static int right_shift(unsigned char p) { return 1 << p; }
static int both(unsigned char p, unsigned short q) { return (p < q) + 2 * (p == q) + 4 * (p - q); }
static void right_operands(void) {
    printf("operators %d %d %d %d %d %d\n", right_times(257), right_equal(256), right_unequal(263), right_or(259), right_shift(258), both(258, 65538));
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

typedef unsigned int Count;
typedef long long Signed;
typedef U64 Wide;
typedef Wide Wider;
static I64 step_count(Count n) { n--; return n; }
static I64 step_signed(Signed n) { n++; return n; }
static I64 step_wide(Wide n) { --n; return n; }
static I64 step_wider(Wider n) { I64 old = n++; return old * 100 + n; }
static int rounds(Wide n) { int c = 0; while (n--) c++; return c; }
static int rounds_for(int first, Count n) { int c = 0; for (; n; --n) c++; return c + first; }
static int rounds_comma(Count n, Count m) { int c = 0; for (; n; n--, m--) c++; return c * 100 + m; }
static I64 step_addressed(Count n) { Count *p = &n; (*p)--; n--; return n; }
static I64 step_seventh(int a, int b, int c, int d, int e, int f, Count n) { n--; return n + a + f; }
/* a pointer still steps by what it points to, and a floating object by one */
typedef int *Ints;
typedef struct S *Records;
typedef double Real;
static int step_ints(Ints p) { p++; int middle = *p++; return middle * 10 + *p; }
static int step_records(Records p) { p++; return p->a; }
static double step_real(Real x) { x--; return x; }
static void typedef_steps(void) {
    int ints[3] = {1, 2, 3};
    struct S records[2] = {{4, 0}, {5, 0}};
    printf("typedef %lld %lld %lld %lld %d %d\n", step_count(9), step_signed(9), step_wide(9), step_wider(9), rounds(16), rounds_for(0, 16));
    printf("typedef %d %lld %lld %d %d %g\n", rounds_comma(16, 20), step_addressed(19), step_seventh(1, 2, 3, 4, 5, 6, 9),
           step_ints(ints), step_records(records), step_real(2.5));
}

static I64 widened_or(int p, int q) { p |= q; return p; }
static I64 widened_xor(int p, int q) { p ^= q; return p; }
static I64 widened_add(int p, int q) { p += q; return p; }
static I64 widened_subtract(int p, int q) { p -= q; return p; }
static I64 widened_multiply(int p, int q) { p *= q; return p; }
static I64 widened_divide(int p, int q) { p /= q; return p; }
static double widened_real(int p) { p += -86; return p; }
static double widened_product(int p) { p |= -86; return half * p; }
static int widened_compare(int p, I64 q) { p += -3; return p < q; }
static int table[8] = {0, 1, 2, 3, 4, 5, 6, 7};
static int widened_index(int p) { int *middle = table + 4; p += -3; return middle[p]; }
static int widened_offset(int p) { int *middle = table + 4; p *= -1; return *(middle + p); }
static void widened(void) {
    printf("widened %lld %lld %lld %lld %lld %lld", widened_or(5, -86), widened_xor(5, -86), widened_add(5, -86), widened_subtract(5, 86),
           widened_multiply(5, -86), widened_divide(7, -1));
    printf(" %g %g %d %d %d\n", widened_real(5), widened_product(1), widened_compare(1, 0), widened_index(1), widened_offset(2));
}

int main(void) {
    steps();
    unsigned_sources();
    results();
    right_operands();
    assignments();
    typedef_steps();
    fflush(stdout); /* the last part crashed */
    widened();
    return 0;
}
