// covers: C99-6.7.5.2
/* typeof of the address of an array is a pointer to the whole array, behind more stars and in a declarator of an
 * array too. _Generic tells such types by all extents and by where the array is among the stars. */
#include <stdio.h>

typedef int (*callback)(int);
struct item { char text[20]; };
struct holder { int k; short member[5]; };

static int twice(int x) { return 2 * x; }
static int next(int x) { return x + 1; }
static struct item items[3];
static callback calls[3] = {twice, next, twice};
static const int fixed[4] = {1, 2, 3, 4};
extern long later[6];

#define STEP(p) ((int)((char *)((p) + 1) - (char *)(p)))

static int parameter(int (*row)[7]) {
    __typeof__(row) *m = &row;
    __typeof__(&*row) n = row, *o = &n;
    return (int)sizeof **m + STEP(*o);
}

int main(void) {
    int one[3] = {1, 2, 3}, two[2][3] = {{1, 2, 3}, {4, 5, 6}}, wide[2][4] = {{0}}, seven[7] = {0};
    int *pointers[2][3] = {{0}};
    struct holder h = {0, {1, 2, 3, 4, 5}};

    __typeof__(&one) a = &one, *b = &a, **c = &b, *d[2] = {&a, &a};
    printf("%d %d %d %d\n", (int)sizeof *a, (int)sizeof **b, (int)sizeof ***c, (int)sizeof **d[1]);
    printf("%d %d %d %d %d\n", STEP(a), STEP(*b), STEP(b), STEP(**c), STEP(**b));
    printf("%d %d %d\n", (**b)[2], (***c)[1], (*(*d[1] + 0))[2]);

    __typeof__(&two) e = &two, *f = &e;
    __typeof__(two + 0) i = two + 1, *j = &i;
    printf("%d %d %d %d %d %d\n", (int)sizeof **f, (int)sizeof ***f, (**f)[1][2], (int)sizeof **j, (**j)[1], STEP(*j));

    __typeof__(&items) k = &items, *l = &k;
    __typeof__(&calls) m = &calls, *n = &m;
    __typeof__(&h.member) o = &h.member, *p = &o;
    __typeof__(&later) q = &later, *r = &q;
    printf("%d %d %d %d\n", (int)sizeof **l, (int)sizeof **n, (int)sizeof **p, (int)sizeof **r);
    printf("%d %d %d %d\n", (**n)[1](4), (*(**n + 2))(5), (**p)[4], parameter(&seven));

    __typeof__(&fixed) s = &fixed, *t = &s;
    printf("%d %d\n", (int)sizeof **t, _Generic(&(**t)[1], int *: 1, const int *: 2, default: 3));

    printf("%d %d %d %d\n", _Generic(b, __typeof__(&one) *: 1, default: 2), _Generic(*b, __typeof__(&one): 1, default: 2),
           _Generic(b, __typeof__(&one): 1, default: 2), _Generic(b, int **: 1, default: 2));
    printf("%d %d %d %d\n", _Generic(f, __typeof__(&two) *: 1, default: 2), _Generic(f, __typeof__(&wide) *: 1, default: 2),
           _Generic(&two, __typeof__(&wide): 1, default: 2), _Generic(&pointers, __typeof__(&two) *: 1, default: 2));
    (void)wide; (void)pointers;
    return 0;
}

long later[6];
