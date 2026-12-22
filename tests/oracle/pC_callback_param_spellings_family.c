/* A parameter may be written many ways in the type of a function pointer: with register or a qualifier before or
 * after the type, or with an attribute, in a list of any length.  None changes what the function receives.  Each
 * spelling stands twice in a list with a float between and a double after, for four kinds of parameter, and the
 * function is called directly and through a pointer, a typedef, a member and a callback.  A parameter of function type
 * is a pointer, whatever the function returns: win/x86_64 took float (int) in a pointer type for a float.  x86_64 refused some of these
 * spellings, and on arm64 a float or a double written so arrived in the wrong place.  Every backend runs every row;
 * pC_callback_param_parens_family.c has the spellings that Tape refuses. */
#include <stdio.h>

typedef float F;
typedef unsigned char B;
struct R { int a; float b; };

static float gf = 2.5f;
static double gd = 3.25;
static unsigned char gu = 200;
static struct R gr = {3, 1.5f};
static int bad, rows;

static void check(const char *what, const char *how, double got, double want) {
    rows++;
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

#define PLAIN(T, v) T v
#define REGISTER(T, v) register T v
#define REGISTER_TYPE(T, v) register T
#define TYPE_REGISTER(T, v) T register v
#define CONST_REGISTER(T, v) const register T v
#define REGISTER_CONST(T, v) register const T v
#define CONST8 const const const const const const const const
#define LONG(T, v) register CONST8 CONST8 CONST8 CONST8 CONST8 CONST8 T v /* over 256 bytes with the rest of the list */
#define ATTRIBUTE_FIRST(T, v) __attribute__((unused)) T v
#define ATTRIBUTE_MIDDLE(T, v) T __attribute__((unused)) v

SCALARS(plain, PLAIN) RECORD(plain, PLAIN)
SCALARS(reg, REGISTER)
SCALARS(reg_type, REGISTER_TYPE)
SCALARS(type_reg, TYPE_REGISTER)
SCALARS(const_reg, CONST_REGISTER)
SCALARS(reg_const, REGISTER_CONST)
SCALARS(long_list, LONG)
SCALARS(attr_first, ATTRIBUTE_FIRST)
SCALARS(attr_middle, ATTRIBUTE_MIDDLE)

/* parameters that are functions, against names in parentheses; a float follows each */
typedef int I;
static double twice(int a) { return a * 2.0; }
static double three(void) { return 3.0; }
static float half(int a) { return (float)a * 0.5f; }
static double take_twice(double p(int), float x) { return p(2) * 10 + x; }
static double take_three(double p(void), float x) { return p() * 10 + x; }
static double take_half(float p(int), float x) { return p(3) * 10 + x; }
static double take_half_pointer(float (*p)(int), float x) { return p(3) * 10 + x; }
static double take_array(double *v, float x) { return v[1] * 10 + x; }
static double in_int(double (*h)(double (int), float)) { return h(twice, gf); }
static double in_void(double (*h)(double (void), float)) { return h(three, gf); }
static double in_alias(double (*h)(double (I), float)) { return h(twice, gf); }
static double in_alias_name(double (*h)(double (I i), float)) { return h(twice, gf); }
static double in_name(double (*h)(double p(int), float x)) { return h(twice, gf); }
static double in_pointer(double (*h)(double (*p)(int), float)) { return h(twice, gf); }
static double array[3] = {0, 1.5, 0};
static double in_star(double (*h)(double (*v), float)) { return h(array, gf); }
static double in_restrict_type(double (*h)(double *__restrict, float)) { return h(array, gf); }
static double in_restrict_c99(double (*h)(double *restrict v, float)) { return h(array, gf); }

/* a function returning float, spelled as a function or as a pointer in the definition and in the pointer type */
static double (*float_function)(float (int), float);
static double (*float_function_name)(float p(int), float x);
static double (*float_pointer)(float (*)(int), float);
static double (*float_pointer_name)(float (*p)(int), float x);
static double in_float(double (*h)(float (int), float)) { return h(half, gf); }
static double in_float_name(double (*h)(float p(int), float x)) { return h(half, gf); }
static double in_float_pointer(double (*h)(float (*)(int), float)) { return h(half, gf); }
static double in_float_pointer_name(double (*h)(float (*p)(int), float x)) { return h(half, gf); }
static void floats(const char *what, double (*f)(float (*)(int), float)) {
    float_function = f;
    float_function_name = f;
    float_pointer = f;
    float_pointer_name = f;
    check(what, "float (int)", float_function(half, gf), 17.5);
    check(what, "float p(int)", float_function_name(half, gf), 17.5);
    check(what, "float (*)(int)", float_pointer(half, gf), 17.5);
    check(what, "float (*p)(int)", float_pointer_name(half, gf), 17.5);
    check(what, "callback float (int)", in_float(f), 17.5);
    check(what, "callback float p(int)", in_float_name(f), 17.5);
    check(what, "callback float (*)(int)", in_float_pointer(f), 17.5);
    check(what, "callback float (*p)(int)", in_float_pointer_name(f), 17.5);
}

int main(void) {
    RUN(plain); plain_record_run();
    RUN(reg); RUN(reg_type); RUN(type_reg); RUN(const_reg); RUN(reg_const); RUN(long_list); RUN(attr_first); RUN(attr_middle);
    check("function", "T (int)", in_int(take_twice), 42.5);
    check("function", "T (void)", in_void(take_three), 32.5);
    check("function", "T (typedef)", in_alias(take_twice), 42.5);
    check("function", "T (typedef name)", in_alias_name(take_twice), 42.5);
    check("function", "T name(int)", in_name(take_twice), 42.5);
    check("function", "T (*name)(int)", in_pointer(take_twice), 42.5);
    floats("defined float p(int)", take_half);
    floats("defined float (*p)(int)", take_half_pointer);
    check("pointer", "T (*name)", in_star(take_array), 17.5);
    check("pointer", "T *__restrict", in_restrict_type(take_array), 17.5);
    check("pointer", "T *restrict name", in_restrict_c99(take_array), 17.5);
    printf("callback parameter spellings rows=%d bad=%d\n", rows, bad);
    return bad != 0;
}
