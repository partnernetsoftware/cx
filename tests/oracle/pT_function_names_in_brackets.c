/* C99 6.7.5p6, 6.7.5.3: a function is declared with its name in brackets, or with a typedef for its type; library functions
 * without their header, functions of the program, results that are pointers to functions, and names that are objects. */
int printf(const char*,...);
typedef double F(double), (G)(double); typedef F H;
extern F exp2; extern G log2; H (expm1); static F own; F *p = exp2, *q;
double (*((pick))(int))(double);
double (*(pick)(int n))(double) { return n ? log2 : exp2; }
static double own(double x) { return x + 1; }
struct s { F *m; int cbrt; };
int cbrtf(int cbrt) { { double cbrt = 2; if (cbrt > 3) return 7; } return cbrt + 1; }
int (main)(void) {
    struct s v = {expm1, 3}; F log1p, *r = log1p; q = own; double (hypot)(double, double);
    printf("%.17g %.17g %.17g %.17g %.17g %.17g\n", exp2(3), log2(8), expm1(0.5), pick(0)(2), pick(1)(4), p(4));
    printf("%.17g %.17g %.17g %d %d %.17g\n", v.m(0.25), r(0.5), q(1), v.cbrt, cbrtf(3), hypot(3, 4));
    return 0;
}
