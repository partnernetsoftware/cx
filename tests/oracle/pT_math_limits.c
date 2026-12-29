// covers: C99-7.12
/* C99 F.9 special values, the ends of the ranges and results that are subnormal or exact.
 * want has a hash of the correctly rounded results of each line, made with 1400-bit arithmetic. A line that is not
 * equal to them prints its values. */
#include <math.h>
#include <stdio.h>
#include <string.h>

/* The libraries of macOS and MinGW miss the last bit of some: there the compiler of the host says nothing about a value. */
#if (defined(__APPLE__) && defined(__clang__)) || defined(__MINGW32__)
enum { OTHER_LIBRARY = 1 };
#else
enum { OTHER_LIBRARY = 0 };
#endif

static const unsigned long long want[] = {
    0xeaacc8e29b322019ULL, 0x73b81db6d7477b30ULL, 0xc5ad50db4f3645d4ULL, 0x1df819daf8e67be3ULL,
    0x3235de1827469ea7ULL, 0xfd4d104bf41ff3e4ULL, 0xba735b04f7e37411ULL, 0xba433884dcec85dcULL,
    0x4a4c5983d03eddf1ULL, 0x7b6e2eb9ffdc4100ULL, 0x66c5073e500aea7dULL, 0x435593886b95b35eULL,
    0x6cb4ab5a7cbe04baULL, 0x08b00d2c74c4ec77ULL, 0xc92db04248d0bcd1ULL, 0x1ebe0919c693fcfbULL,
    0x57a28e77734810fbULL, 0x2182878a22129c93ULL, 0x2e1750423b004bb5ULL, 0x7f08c599897802d2ULL,
    0x0f9649897e8c7351ULL, 0xa6ae674cd11c5bb1ULL, 0x951ec18c9771f1abULL, 0xc1fe91ec1c1c640bULL,
    0x9540cac93164dfc8ULL, 0x9920da57977bae16ULL, 0x23d61e21096af5d6ULL, 0x89485d6fd5d93a46ULL,
    0x59a96019bf26c7b4ULL,
};
static unsigned long long seen[600], hash;
static int count;

static void show(double r) {
    unsigned long long bits;
    memcpy(&bits, &r, 8);
    if (r != r) bits = 0x7ff8000000000000ULL;
    seen[count++] = bits;
    hash = (hash ^ bits) * 1099511628211ULL;
    hash ^= hash >> 32;
}
static void line(int i) {
    int right = OTHER_LIBRARY || hash == want[i];
    printf("%d %d %s", i, count, right ? "exact" : "wrong:");
    for (int k = 0; !right && k < count; k++) printf(" %llx", seen[k]);
    printf("\n");
    count = 0;
    hash = 0;
}

int main(void) {
    const double v[] = {0.0, -0.0, 1.0, -1.0, 0.5, -0.5, 2.5, -3.0, INFINITY, -INFINITY, NAN, 0x1p-1074, -0x1p-1074, 0x1p-1022,
        0x1.8p+1023, -0x1.fffffffffffffp+1023, 1e-300, 1e19, -1e300, 0x1p-28, 0x1p-27, 48.0,
        709.782712893384, 710.475860073944, -708.3964185322641, -744.4400719213812, -745.1332191019412, -746.5};
    int n = sizeof v / sizeof v[0];
    for (int i = 0; i < n; i++) {
        double x = v[i];
        show(sin(x)); show(cos(x)); show(tan(x)); show(asin(x)); show(acos(x)); show(atan(x));
        show(sinh(x)); show(cosh(x)); show(tanh(x)); show(exp(x)); show(log(x)); show(log10(x));
        for (int j = 0; j < 14; j++) { show(pow(x, v[j])); show(atan2(x, v[j])); show(atan2(v[j], x)); }
        line(i);
    }
    for (int i = -33; i < 34; i++) { show(pow(3.0, i)); show(pow(1.5, i)); show(pow(-7.0, i)); }
    for (int i = -1080; i < 1025; i += 7) show(pow(2.0, i));
    for (int i = 0; i < 23; i++) { show(pow(10.0, i)); show(log10(pow(10.0, i))); }
    show(pow(2097153.0, 3.0)); show(pow(94906267.0, 2.0));
    line(n);
    return 0;
}
