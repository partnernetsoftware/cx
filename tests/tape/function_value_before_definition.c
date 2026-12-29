/* The value of a function that is taken before its definition, among them one with an identifier list, and a value
 * converted to a type with parameters. */
int printf(const char *, ...);
struct Pair { double x, y; };
struct Big { long v[5]; };
int plain();
double real();
float single(float);
struct Pair pair();
struct Big big();
int old();
int never();
static int hidden();
long many();
int (*const table[])() = {plain, old};
double (*early)() = real;
static int number(int (*p)()) { return p == plain; }
int apply(int (*f)(double), double x) { return f(x); }
int main(void) {
    int (*p)(double) = plain;
    int (*q)() = plain;
    double (*r)(double, int) = real;
    float (*s)(float) = single;
    struct Pair (*t)(double) = pair;
    struct Big (*b)(struct Pair, long) = big;
    long (*m)(int, double, int, int, int, int, int, int, double) = many;
    int (*h)(double) = hidden;
    int (*o)(int, int) = old;
    printf("%d %d %d\n", p(2.5), p == plain, number(q));
    printf("%g %g %g\n", r(1.5, 2), (double)s(3.5f), t(4).y);
    struct Pair a = {1.5, 2.5};
    printf("%ld %ld\n", b(a, 7).v[4], m(1, 2.5, 3, 4, 5, 6, 7, 8, 9.5));
    printf("%d %d %d\n", h(1.25), o(3, 4), apply(plain, 9));
    printf("%d %d\n", table[0] == (int (*)())p, table[1] == (int (*)())o);
    printf("%g %d\n", ((double (*)(double, int))early)(2, 3), early == real);
    double (*none)() = real;
    int (*few)() = old;
    printf("%g %d\n", none(2.5, 4), few(6, 7));
    return 0;
}
int plain(double a) { return (int)(a * 4); }
double real(double a, int b) { return a * b; }
float single(float a) { return a * 2; }
struct Pair pair(double a) { struct Pair p = {a, a + 1}; return p; }
struct Big big(struct Pair p, long n) { struct Big b = {{0, 0, 0, 0, (long)(p.x + p.y) + n}}; return b; }
int old(a, b) int a, b; { return a * b; }
static int hidden(double a) { return (int)(a * 8); }
long many(int a, double b, int c, int d, int e, int f, int g, int h, double i) { return a + (long)(b * 2) + c + d + e + f + g + h + (long)(i * 2); }
