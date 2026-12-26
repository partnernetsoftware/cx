/* A pointer to a function declared with typeof of an expression: a call through it converts the arguments. */
int printf(const char *, ...);
typedef double unary(double);
struct table { double (*member)(double); };

static double one(double x) { return x + 1; }
static double two(double x) { return x + 2; }
static float single(float x) { return x + 2; }
static long long narrow(signed char x) { return x; }
static long long wide(long long x) { return x; }
static int truth(_Bool x) { return x; }
static double mixed(int a, double b, float c, unsigned short d) { return a + b * 10 + c * 100 + d; }

int main(int count, char **names) {
    struct table s = {one}, *ps = &s;
    double (*array[2])(double) = {one, two}, (*pointer)(double) = two;
    (void)names;
    __typeof__(count ? one : two) *from_conditional = 0;
    __typeof__(count ? &one : &two) a = one;
    __typeof__(count ? pointer : one) b = two;
    __typeof__(pointer) c = pointer;
    __typeof__(one) *d = one;
    __typeof__(&one) e = one;
    __typeof__(&single) f = single;
    __typeof__(&narrow) g = narrow;
    __typeof__(&wide) h = wide;
    __typeof__(&truth) i = truth;
    __typeof__(s.member) j = one;
    __typeof__(ps->member) k = two;
    __typeof__(array[1]) l = two;
    __typeof__((unary *)0) m = one;
    static __typeof__(&mixed) n = mixed;
    printf("%d\n", from_conditional == 0);
    printf("%g %g %g %g %g\n", a(3), b(3), c(3), d(3), e(3));
    printf("%g %lld %lld %d\n", (double)f(3), g(299 + count), h(-3), i(255 + count));
    printf("%g %g %g %g\n", j(3), k(3), l(3), m(3));
    printf("%g\n", n(count + 0.9, 2, 3, 65536 + count));
    return 0;
}
