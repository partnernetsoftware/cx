/* typeof of a function is the type of the function, so a star after it is the pointer to it. */
#include <stdio.h>
static const char *word(int a) { return a ? "yes" : "no"; }
static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }
typedef int (*binary)(int, int);
static binary pick(int n) { return n ? add : sub; }
static double half(double a) { return a / 2; }
static __typeof__(word) *file_word = word;
static __typeof__(add) *table[2] = {add, sub};
struct entry { __typeof__(word) *name; __typeof__(add) *op; };
typedef __typeof__(half) *halver;
static int with(__typeof__(add) *f, int a, int b) { return (*f)(a, b); }

int main(void) {
    int (*op)(int, int) = add;
    __typeof__(word) *x = word;
    __typeof__(add) *t = sub, *u = &add;
    __typeof__(*op) *v = op;
    __typeof__((sub)) *w = sub;
    __typeof__(op) k = add, *p = &op;
    __typeof__(&add) q = sub;
    __typeof__(add) **r = &t;
    __typeof__(&add) *s = &q;
    __typeof__(pick(1)) *m = &op;
    struct entry e = {word, add};
    halver h = half;
    printf("%s %s %s\n", x(1), (*x)(0), (**x)(1));
    printf("%d %d %d %d\n", t(7, 3), (*t)(7, 3), u(7, 3), (*u)(7, 3));
    printf("%d %d %d %d\n", v(7, 3), (*v)(7, 3), w(7, 3), (*w)(7, 3));
    printf("%d %d %d %d\n", k(7, 3), (*k)(7, 3), (*p)(7, 3), (**p)(7, 3));
    printf("%d %d %d %d\n", q(7, 3), (*q)(7, 3), (*r)(7, 3), (**r)(7, 3));
    printf("%d %d %d %d\n", (*s)(7, 3), (**s)(7, 3), (*m)(7, 3), (**m)(7, 3));
    printf("%s %s %d %d\n", file_word(1), (*file_word)(0), (*table[0])(7, 3), table[1](7, 3));
    printf("%s %s %d %d\n", e.name(1), (*e.name)(0), e.op(7, 3), (*e.op)(7, 3));
    printf("%.2f %.2f %d %d\n", h(5.0), (*h)(3.0), with(add, 7, 3), with(sub, 7, 3));
    printf("%d %d %d\n", (int)(sizeof x == sizeof(void *)), *x(1) == 'y', *(*x)(0) == 'n');
    t = add;
    printf("%d %d\n", (*r)(7, 3), (*(__typeof__(sub) *)t)(7, 3));
    return 0;
}
