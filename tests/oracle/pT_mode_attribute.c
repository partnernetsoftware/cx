/* GNU C: __attribute__((mode(M))) among the specifiers gives a number the machine type M. */
#include <stdio.h>
#define MODE(m) __attribute__((mode(m)))
typedef float MODE(DF) wide_t;
typedef unsigned int MODE(QI) byte_t;
typedef unsigned MODE(__HI__) half_t;
typedef int __attribute__((__mode__(__DI__))) long_t;
struct record { char tag; float MODE(DF) real; int MODE(HI) small; unsigned int MODE(DI) big; };

static float MODE(DF) global = 1.1;
static MODE(DF) float first = 2.2;
static int MODE(DI) far = 1LL << 40;
int mode = 7; /* the word is a name like any other */

static double twice(float MODE(DF) x) { return x * 2; }
static double before(MODE(DF) float x, int MODE(DI) n) { return x + (double)n; }
static double typed(wide_t x) { return x / 4; }
static float narrow(double MODE(SF) x) { return x; }
static int cut(int MODE(QI) a, unsigned int MODE(HI) b) { return a + b; }
static long long word(int MODE(word) a) { return a; }
static double prototype(int, float MODE(DF));
static double prototype(int n, float MODE(DF) x) { return n * x; }
static double thrice(double x) { return x * 3; }
static double call(double (*f)(float MODE(DF))) { return f(1.1); }
static int listed(int __attribute__((mode(QI), unused)) a, int __attribute__((unused, mode(HI))) b) { return a + b; }

int main(void) {
    float MODE(DF) local = 1.1, second = 2.2;
    static float
        MODE(DF)
        kept = 5.5;
    struct record r = {1, 1.1, 70000 - 65536, 1ULL << 40};
    long_t big = 1LL << 41;
    byte_t b = (byte_t)300;
    half_t h = (half_t)70000;
    printf("%.17g %.17g %.17g %lld\n", global, first, kept, (long long)far);
    printf("%.17g %.17g %.17g %.17g\n", twice(1.1), before(1.1, 1LL << 33), typed(1.1), narrow(1.1));
    printf("%d %lld %.17g %.17g %d\n", cut((signed char)200, (unsigned short)70000), word(1LL << 42), prototype(2, 1.1), call(thrice), listed(3, 4));
    printf("%.17g %.17g %.17g %d %llu\n", local, second, r.real, r.small, (unsigned long long)r.big);
    printf("%lld %d %d %d\n", (long long)big, b, h, mode);
    printf("%d %d %d %d %d\n", (int)sizeof(struct record), (int)sizeof local, (int)sizeof(byte_t), (int)sizeof(half_t), (int)sizeof(long_t));
    printf("%d %d\n", _Generic(local, double: 1, float: 2, default: 3), _Generic(b, unsigned char: 1, default: 2));
    printf("%s\n", "float __attribute__((mode(DF))) stays");
    return __LINE__ == 44 ? 0 : 1;
}
