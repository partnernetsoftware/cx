// covers: C11-6.5.1.1
/* _Generic on an expression that is a pointer to function: an address, a member, an element. The default x86_64 back
 * end takes default for each of them without a word, so this case is not in tests/oracle. */
#include <stdio.h>

typedef double (*mix)(double, int, float);
typedef double (*two)(double, int);
typedef int (*one)(int);
typedef int (*real)(double);

static double f_mix(double a, int b, float c) { return a * 100 + b * 10 + c; }
static int f_one(int a) { return a; }

#define KIND(e) _Generic(e, two: 1, mix: 2, real: 3, one: 4, default: 0)

struct box { mix m; one t[2]; };

int main(void) {
    struct box b = {f_mix, {f_one, f_one}}, *p = &b;
    mix table[2] = {f_mix, f_mix};
    printf("%d %d %d %d\n", KIND(&f_mix), KIND(*f_mix), KIND(&f_one), KIND(*f_one));
    printf("%d %d %d %d\n", KIND(b.m), KIND(p->t[1]), KIND(table[1]), KIND(*(table + 1)));
    return 0;
}
