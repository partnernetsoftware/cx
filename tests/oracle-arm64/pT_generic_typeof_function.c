// covers: C11-6.5.1.1
/* An association that typeof of a function makes: the parameters come from the declaration or from the pointer.
 * The default x86_64 back end takes default for most of them without a word, so this case is not in tests/oracle. */
#include <stdio.h>

typedef double (*mix)(double, int, float);
typedef mix (*pick)(double);
static double sum(double a, int b, float c) { return a * 100 + b * 10 + c; }
static double sub(double a, int b, float c) { return a - b - c; }
static int two(int a, int b) { return a * 10 + b; }
static mix choose(double k) { return k > 1 ? sum : sub; }
static mix table[2] = {sub, sum};
static int copy(char *to, const char *from, long n) { return n > 0 && to != from; }
static int (*keep)(char *, const char *, long) = copy;
static struct { mix m[2]; pick p; } box = {{sub, sum}, choose};

int main(void) {
    printf("%g\n", _Generic(sum, __typeof__(sum) *: sum, default: sub)(1, 2, 3));
    printf("%g\n", _Generic(sum, __typeof__(two) *: sub, default: sum)(1, 2, 3));
    printf("%g\n", _Generic(sum, __typeof__(*(table + 1)): sum, default: sub)(1, 2, 3));
    printf("%g\n", _Generic(sum, __typeof__(**(table + 1)) *: sum, default: sub)(1, 2, 3));
    printf("%g\n", _Generic(choose, __typeof__(choose) *: choose, default: choose)(2)(1, 2, 3));
    printf("%d\n", _Generic(choose, __typeof__(choose) *: 1, default: 0));
    printf("%d\n", _Generic(choose, __typeof__(*&choose) *: 1, default: 0));
    printf("%d\n", _Generic(choose, __typeof__(box.p): 1, default: 0));
    printf("%d\n", _Generic(box.m[1], __typeof__(sum) *: 1, default: 0));
    printf("%d %d\n", _Generic(copy, __typeof__(*keep) *: 1, default: 0), _Generic(keep, __typeof__(copy) *: 1, default: 0));
    return 0;
}
