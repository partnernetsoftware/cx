/* typeof of a callback keeps the parameters of the operand, whatever was declared before: the arguments of a call through
 * the new object are converted. */
int printf(const char *, ...);
static double add(double x) { return x + 1; }
static double mix(int a, double b, float c, char d) { return a + b * 10 + c * 100 + d * 1000; }
static int narrow(unsigned char c, _Bool b) { return c * 10 + b; }
static int two(int a, int b) { return a + b; }
typedef int (*pair)(int, int);
struct s { int z; double (*m)(double); double (*row[2])(int, double, float, char); };
int main(void) {
    double (*a)(double) = add;
    __typeof__(a) first = a;
    double (*table[2])(double) = {add, add};
    struct s k = {1, add, {mix, mix}}, *p = &k;
    int (*n)(unsigned char, _Bool) = narrow;
    pair last = two; /* the parameters that must not be taken */
    __typeof__(a) b = add;
    pair again = two;
    __typeof__(p->m) c = add;
    __typeof__(table[1]) d = add;
    pair more = two;
    __typeof__(p->row[1]) e = mix;
    __typeof__(n) f = narrow;
    pair end = two;
    int wide = 511; /* the call narrows it */
    __typeof__(&*a) g = add;
    __typeof__(1 ? a : b) h = add;
    printf("%g %g %g %g\n", first(3), b(3), c(4), d(5));
    printf("%g %d\n", e(1, 2, 3, 4), f(wide, 8));
    printf("%g %g\n", g(6), h(7));
    printf("%d\n", last(1, 2) + again(1, 2) + more(1, 2) + end(1, 2));
    return 0;
}
