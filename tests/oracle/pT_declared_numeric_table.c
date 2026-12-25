/* Mathematics declared by the program: three calls in one argument list, then through a pointer,
 * with the caller's locals checked after them. */
int printf(const char *, ...);
double sin(double);
double cos(double);
double tan(double);
double exp(double);
double log(double);
double sinh(double);
double cosh(double);
double tanh(double);
double asin(double);
double acos(double);
double atan(double);
double trunc(double);
double floor(double);
double ceil(double);
double round(double);
double cbrt(double);
double log10(double);
double fabs(double);
double sqrt(double);
double atan2(double, double);
double pow(double, double);
double fmod(double, double);
double copysign(double, double);
double fmin(double, double);
double fmax(double, double);
double hypot(double, double);
double ldexp(double, int);
double frexp(double, int *);
double strtod(const char *, char **);
double atof(const char *);

#define BEGIN int k = 5, i1 = 0, i2 = 0, i3 = 0; long long v[4] = {1, 2, 3, 4}; double u = 0.25, w = 0.75;
#define END(name) printf("%s %d %d %d %d %lld %lld %lld %lld %g %g\n", name, k, i1, i2, i3, v[0], v[1], v[2], v[3], u, w);
#define TEST(name, type, a, b, c) \
    static void test_##name(void) { \
        BEGIN \
        double first = name a; \
        printf("%d %.12g\n", k, first); \
        printf("%d %.12g %.12g %.12g %s\n", 7, name a, name b, name c, "tail"); \
        double (*volatile p) type = name; \
        printf("%s %.12g %.12g %.12g %d\n", "head", p a, p b, p c, 9); \
        END(#name) \
    }

TEST(sin, (double), (u), (0.5), (w))
TEST(cos, (double), (u), (0.5), (w))
TEST(tan, (double), (u), (0.5), (w))
TEST(exp, (double), (u), (0.5), (w))
TEST(log, (double), (u), (0.5), (w))
TEST(sinh, (double), (u), (0.5), (w))
TEST(cosh, (double), (u), (0.5), (w))
TEST(tanh, (double), (u), (0.5), (w))
TEST(asin, (double), (u), (0.5), (w))
TEST(acos, (double), (u), (0.5), (w))
TEST(atan, (double), (u), (0.5), (w))
TEST(trunc, (double), (u), (0.5), (w))
TEST(floor, (double), (u), (0.5), (w))
TEST(ceil, (double), (u), (0.5), (w))
TEST(round, (double), (u), (0.5), (w))
TEST(cbrt, (double), (u), (0.5), (w))
TEST(log10, (double), (u), (0.5), (w))
TEST(fabs, (double), (u), (0.5), (w))
TEST(sqrt, (double), (u), (0.5), (w))
TEST(atan2, (double, double), (u, 0.5), (0.5, 0.3), (w, u))
TEST(pow, (double, double), (u, 0.5), (0.5, 0.3), (w, u))
TEST(fmod, (double, double), (u, 0.5), (0.5, 0.3), (w, u))
TEST(copysign, (double, double), (u, 0.5), (0.5, 0.3), (w, u))
TEST(fmin, (double, double), (u, 0.5), (0.5, 0.3), (w, u))
TEST(fmax, (double, double), (u, 0.5), (0.5, 0.3), (w, u))
TEST(hypot, (double, double), (u, 0.5), (0.5, 0.3), (w, u))
TEST(frexp, (double, int *), (u, &i1), (8.0, &i2), (100.0, &i3))
TEST(strtod, (const char *, char **), ("0.1", 0), ("2", 0), ("3e5", 0))
TEST(atof, (const char *), ("0.1"), ("2"), ("3e5"))

/* Through a pointer ldexp is refused on Windows. */
static void test_ldexp(void) {
    BEGIN
    printf("%d %.12g %.12g %.12g %s\n", 7, ldexp(u, 1), ldexp(0.5, 5), ldexp(w, -3), "tail");
    END("ldexp")
}

int main(void) {
    test_sin();
    test_cos();
    test_tan();
    test_exp();
    test_log();
    test_sinh();
    test_cosh();
    test_tanh();
    test_asin();
    test_acos();
    test_atan();
    test_trunc();
    test_floor();
    test_ceil();
    test_round();
    test_cbrt();
    test_log10();
    test_fabs();
    test_sqrt();
    test_atan2();
    test_pow();
    test_fmod();
    test_copysign();
    test_fmin();
    test_fmax();
    test_hypot();
    test_ldexp();
    test_frexp();
    test_strtod();
    test_atof();
    return 0;
}
