/* The spellings of callback parameters that Tape refuses with a message: a name in parentheses (that of a tag, one of any
 * length, one behind an attribute or a comment), an attribute after the name, the GNU forms of the qualifiers, and
 * register, a qualifier with it or an attribute before a record.  The default backends take
 * them all; the calls are those of pC_callback_param_spellings_family.c.  On Linux with Tape this file checks nothing
 * and prints the last line only, so its result there says nothing about Tape. */
#include <stdio.h>

#ifndef __CX_LINUX_TAPE__
typedef float F;
typedef unsigned char B;
struct R { int a; float b; };

static float gf = 2.5f;
static double gd = 3.25;
static unsigned char gu = 200;
static struct R gr = {3, 1.5f};
static int bad;

static void check(const char *what, const char *how, double got, double want) {
    if (got != want) { bad++; printf("%s %s got %g want %g\n", what, how, got, want); }
}

#define NUMBER(v) ((double)(v))
#define FIELD(v) ((double)(v).b)

/* Q and R spell the parameters of type T in the pointer types; the function itself spells them plainly */
#define CASE(NAME, T, ARG, VALUE, Q, R) \
    static double NAME(int a, T q, float b, T r, double c) { \
        return a + VALUE(q) * 3 + b * 5 + VALUE(r) * 7 + c * 11; \
    } \
    static double (*NAME##_p)(int, Q, float b, R, double) = NAME; \
    typedef double (*NAME##_t)(int, Q, float b, R, double); \
    static struct { int k; double (*m)(int, Q, float b, R, double); } NAME##_s = {1, NAME}; \
    static double NAME##_c(double (*h)(int, Q, float b, R, double)) { return h(1, ARG, gf, ARG, gd); } \
    static void NAME##_run(void) { \
        NAME##_t t = NAME; \
        double want = 1 + VALUE(ARG) * 10 + 2.5 * 5 + 3.25 * 11; \
        check(#NAME, "direct", NAME(1, ARG, gf, ARG, gd), want); \
        check(#NAME, "pointer", NAME##_p(1, ARG, gf, ARG, gd), want); \
        check(#NAME, "typedef", t(1, ARG, gf, ARG, gd), want); \
        check(#NAME, "member", NAME##_s.m(1, ARG, gf, ARG, gd), want); \
        check(#NAME, "callback", NAME##_c(NAME), want); \
    }
#define SCALARS(NAME, SPELL) \
    CASE(NAME##_float, float, gf, NUMBER, SPELL(float, q), SPELL(float, r)) \
    CASE(NAME##_double, double, gd, NUMBER, SPELL(double, q), SPELL(double, r)) \
    CASE(NAME##_alias, F, gf, NUMBER, SPELL(F, q), SPELL(F, r)) \
    CASE(NAME##_byte, B, gu, NUMBER, SPELL(B, q), SPELL(B, r))
#define RECORD(NAME, SPELL) CASE(NAME##_record, struct R, gr, FIELD, SPELL(struct R, q), SPELL(struct R, r))
#define RUN(NAME) NAME##_float_run(); NAME##_double_run(); NAME##_alias_run(); NAME##_byte_run()

#define REGISTER(T, v) register T v
#define TYPE_REGISTER(T, v) T register v
#define CONST_REGISTER(T, v) const register T v
#define ATTRIBUTE_FIRST(T, v) __attribute__((unused)) T v
#define ATTRIBUTE_MIDDLE(T, v) T __attribute__((unused)) v
#define ATTRIBUTE_LAST(T, v) T v __attribute__((unused))
#define GNU_CONST(T, v) __const T v
#define GNU_CONST_PAREN(T, v) __const__ T (v)
#define GNU_VOLATILE(T, v) __volatile T v
#define GNU_VOLATILE_PAREN(T, v) __volatile__ T (v)
#define ATTRIBUTE_INSIDE(T, v) T (__attribute__((unused)) v)
#define PAREN(T, v) T (v)
#define PARENS(T, v) T ((v))
#define REGISTER_PAREN(T, v) register T (v)
#define CONST_PAREN(T, v) T const (v)

RECORD(reg, REGISTER) RECORD(type_reg, TYPE_REGISTER) RECORD(const_reg, CONST_REGISTER)
RECORD(attr_first, ATTRIBUTE_FIRST) RECORD(attr_middle, ATTRIBUTE_MIDDLE)
SCALARS(attr_last, ATTRIBUTE_LAST) RECORD(attr_last, ATTRIBUTE_LAST)
SCALARS(paren, PAREN) RECORD(paren, PAREN)
SCALARS(parens, PARENS) RECORD(parens, PARENS)
SCALARS(reg_paren, REGISTER_PAREN)
SCALARS(const_paren, CONST_PAREN)
SCALARS(gnu_const, GNU_CONST)
SCALARS(gnu_const_paren, GNU_CONST_PAREN)
SCALARS(gnu_volatile, GNU_VOLATILE)
SCALARS(gnu_volatile_paren, GNU_VOLATILE_PAREN)
SCALARS(attr_inside, ATTRIBUTE_INSIDE)

static double twice(int a) { return a * 2.0; }
static double take_twice(double p(int), float x) { return p(2) * 10 + x; }
static double take_array(double *v, float x) { return v[1] * 10 + x; }
static double array[3] = {0, 1.5, 0};
struct Tag { int a; };
union Choice { int a; };
enum Kind { K0, K1 };
static double take_double(double v, float x) { return v * 10 + x; }
static double take_float(float v, float x) { return v * 10 + x; }
static double take_const_array(const double *v, float x) { return v[1] * 10 + x; }
static double take_text(const char *v, float x) { return v[0] * 10 + x; }
/* the arguments and the result of strtol */
static int take_strtol(const char *s, char **end, int base) { return s[1] * 100 + (end == 0) * 10 + base; }
static double in_paren_name(double (*h)(double (p)(int), float)) { return h(twice, gf); }
static double in_array(double (*h)(double (v)[3], float)) { return h(array, gf); }
static double in_array_inside(double (*h)(double (v[3]), float)) { return h(array, gf); }
static int in_strtol(int (*h)(const char *__restrict s, char **__restrict end, int base)) { return h("42", 0, 7); }
static double in_star_const(double (*h)(double *const (v), float)) { return h(array, gf); }
static double in_tag(double (*h)(double (Tag), float)) { return h(1.5, gf); }
static double in_tag_parens(double (*h)(double ((Tag)), float)) { return h(1.5, gf); }
static double in_tag_float(double (*h)(float (Tag), float)) { return h(1.5f, gf); }
static double in_union_tag(double (*h)(register double (Choice), float)) { return h(1.5, gf); }
static double in_enum_tag(double (*h)(double (Kind), float)) { return h(1.5, gf); }
static double in_enum_constant(double (*h)(double (K1), float)) { return h(1.5, gf); }
static double in_comment(double (*h)(double ( /* a */ v), float)) { return h(1.5, gf); }
static double in_name_63(double (*h)(double (a_name_past_the_limit_a_name_past_the_limit_a_name_past_the_lim), float)) { return h(1.5, gf); }
static double in_name_64(double (*h)(double (a_name_past_the_limit_a_name_past_the_limit_a_name_past_the_limi), float)) { return h(1.5, gf); }
static double in_name_70(double (*h)(double (a_name_past_the_limit_a_name_past_the_limit_a_name_past_the_limit_a_na), float)) { return h(1.5, gf); }
static double in_name_300(double (*h)(double (a_name_past_the_limit_a_name_past_the_limit_a_name_past_the_limit_a_name_past_the_limit_a_name_past_the_limit_a_name_past_the_limit_a_name_past_the_limit_a_name_past_the_limit_a_name_past_the_limit_a_name_past_the_limit_a_name_past_the_limit_a_name_past_the_limit_a_name_past_the_limit_a_name_past_th), float)) { return h(1.5, gf); }
static double in_float_name_64(double (*h)(float (a_name_past_the_limit_a_name_past_the_limit_a_name_past_the_limi), float)) { return h(1.5f, gf); }
static double in_const_pointer(double (*h)(const double *const (v), float)) { return h(array, gf); }
static double in_restrict(double (*h)(double *__restrict v, float)) { return h(array, gf); }
static double in_restrict_paren(double (*h)(double *__restrict__ (v), float)) { return h(array, gf); }
static double in_text(double (*h)(__const char *v, float)) { return h("A", gf); }
static double in_text_restrict(double (*h)(const char *__restrict v, float)) { return h("A", gf); }
static double in_array_63(double (*h)(double (a_name_past_the_limit_a_name_past_the_limit_a_name_past_the_lim)[3], float)) { return h(array, gf); }
#endif

int main(void) {
#ifndef __CX_LINUX_TAPE__
    reg_record_run(); type_reg_record_run(); const_reg_record_run(); attr_first_record_run(); attr_middle_record_run();
    RUN(attr_last); attr_last_record_run();
    RUN(paren); paren_record_run();
    RUN(parens); parens_record_run();
    RUN(reg_paren); RUN(const_paren);
    RUN(gnu_const); RUN(gnu_const_paren); RUN(gnu_volatile); RUN(gnu_volatile_paren); RUN(attr_inside);
    check("function", "T (name)(int)", in_paren_name(take_twice), 42.5);
    check("array", "T (name)[3]", in_array(take_array), 17.5);
    check("array", "T (name[3])", in_array_inside(take_array), 17.5);
    check("pointer", "T *const (name)", in_star_const(take_array), 17.5);
    check("spelling", "name of a struct tag", in_tag(take_double), 17.5);
    check("spelling", "name of a struct tag, twice", in_tag_parens(take_double), 17.5);
    check("spelling", "float, name of a struct tag", in_tag_float(take_float), 17.5);
    check("spelling", "name of a union tag", in_union_tag(take_double), 17.5);
    check("spelling", "name of an enum tag", in_enum_tag(take_double), 17.5);
    check("spelling", "name of an enumerator", in_enum_constant(take_double), 17.5);
    check("spelling", "comment before the name", in_comment(take_double), 17.5);
    check("spelling", "name of 63 characters", in_name_63(take_double), 17.5);
    check("spelling", "name of 64 characters", in_name_64(take_double), 17.5);
    check("spelling", "name of 70 characters", in_name_70(take_double), 17.5);
    check("spelling", "name of 300 characters", in_name_300(take_double), 17.5);
    check("spelling", "float, name of 64 characters", in_float_name_64(take_float), 17.5);
    check("spelling", "const T *const (name)", in_const_pointer(take_const_array), 17.5);
    check("spelling", "T *__restrict name", in_restrict(take_array), 17.5);
    check("spelling", "T *__restrict__ (name)", in_restrict_paren(take_array), 17.5);
    check("spelling", "__const char *", in_text(take_text), 652.5);
    check("spelling", "const char *__restrict", in_text_restrict(take_text), 652.5);
    check("spelling", "T (name of 63 characters)[3]", in_array_63(take_array), 17.5);
    check("spelling", "strtol with __restrict", in_strtol(take_strtol), 5017);
    if (bad) { printf("bad=%d\n", bad); return 1; }
#endif
    puts("callback parameters in parentheses end");
    return 0;
}
