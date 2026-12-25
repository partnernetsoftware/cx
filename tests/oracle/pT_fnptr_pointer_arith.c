// covers: C99-6.5.6 C99-6.5.8
/* What a call through *f returns is a value like any other. A pointer to a pointer to function is an ordinary object pointer: arithmetic, comparison, increment. */
#include <stdio.h>

typedef int (*num)(int);
typedef char *(*str)(int);

static char text[8] = "abcdef";
static int one(int a) { return a + 1; }
static int two(int a) { return a + 2; }
static char *at(int i) { return text + i; }
static char *end(int i) { return text + 6 - i; }
static num nums[3] = {one, two, one};
static str names[2] = {at, end};
struct box { num *n; str *s; };
typedef double (*mix)(double, int, float);
static double sum(double a, int b, float c) { return a * 100 + b * 10 + c; }
static double sub(double a, int b, float c) { return a - b - c; }
static int above(int k, double a) { return a > k; }
static mix mixes[3] = {sum, sub, sum};

static int walk(num *v, str *w, int n) {
    int sum = 0;
    for (num *p = v; p < v + n; p++) sum = sum * 10 + (*p)(1);
    return sum + (*(v + 1))(5) + *(*(w + 1))(2);
}

int main(void) {
    str f = at;
    printf("%c %c %c\n", *(*f)(1), (*f)(2)[1], *(*names[1])(3));
    num *q = nums;
    q += 1;
    printf("%d %d %d\n", (*q)(1), q[1](1), (*(q - 1))(1));
    num *last = q + 1;
    printf("%d %d %d\n", (int)(last - nums), q > nums, last == &nums[2]);
    str *p = names;
    p++;
    puts((*p)(1));
    puts(p[-1](4));
    puts((*--p)(2));
    printf("%d %d\n", (int)(p - names), p != names + 1);
    struct box b = {nums + 1, names + 1};
    num *n = b.n;
    str *s = b.s;
    printf("%d %c\n", (*n)(1), *(*s)(3));
    struct box c = {n + 1, s - 1};
    n = c.n;
    s = c.s;
    printf("%d %c\n", (*n)(1), *(*s)(3));
    printf("%d\n", walk(nums, names, 3));
    /* The offset calls through a pointer of another type; the call converts its arguments to the parameters of the element. */
    int (*t)(int, double) = above;
    mix *m = mixes;
    printf("%g\n", (*(mixes + t(1, 3)))(1, 2, 3));
    printf("%g\n", (*(&mixes[1] - t(1, 3)))(1, 2, 3));
    printf("%g\n", (*(m += t(1, 3)))(1, 2, 3));
    mix local[2] = {sum, sub}, *v = local;
    printf("%g %g\n", (*(v + (t != 0)))(1, 2, 3), (*(v + t(1, 3)))(1, 2, 3));
    return 0;
}
