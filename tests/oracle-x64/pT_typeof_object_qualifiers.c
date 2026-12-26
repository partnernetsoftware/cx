// covers: C99-6.7.3
/* __typeof__ of an object keeps the qualifiers of the object, however it is named; of any other expression it has
   none (C99 6.3.2.1p2), and neither has the controlling expression of _Generic. */
#include <stdio.h>

#define INT(p) _Generic(p, int *: 1, const int *: 2, volatile int *: 3, const volatile int *: 4, default: 9)
#define OF(e) INT((__typeof__(e) *)0)
#define TEXT(p) _Generic(p, char **: 1, const char **: 2, char *const *: 3, default: 9)
#define PTR(p) _Generic(p, int **: 1, int *const *: 2, int *volatile *: 3, default: 9)

typedef int Row[3];
struct pair { int a; const int b; int *const p; int row[2]; };
static const int fixed = 3;
volatile int port;
static const int table[3] = {4, 5, 6};
static const struct pair whole = {1, 2, 0, {3, 4}};
static struct pair part = {5, 6, 0, {7, 8}};

static void parameters(const int c, volatile int v, const int *to, const struct pair *r, struct pair *w) {
    __typeof__(c) a = 1;
    __typeof__(v) b = 2;
    __typeof__(*to) d = 3;
    __typeof__(r->a) e = 4;
    __typeof__(w->a) f = 5;
    __typeof__(w->b) g = 6;
    printf("%d %d %d %d %d %d\n", INT(&a), INT(&b), INT(&d), INT(&e), INT(&f), INT(&g));
    printf("%d %d %d %d\n", OF(to[1]), OF((*r).a), OF((*w).a), OF(r->row[1]));
    printf("%d\n", a + b + d + e + f + g);
}

int main(void) {
    const int x = 1;
    int y = 2;
    int *const keep = &y;
    static const int late = 7;
    const volatile int both = 8;
    __typeof__(x) a = 10, *to = &a;
    __typeof__(y) b = 11;
    __typeof__(fixed) c = 12;
    __typeof__(port) d = 13;
    __typeof__(late) e = 14;
    __typeof__(both) f = 15;
    __typeof__((x)) g = 16;
    static __typeof__(x) h = 17;
    printf("%d %d %d %d %d %d %d %d %d\n", INT(&a), INT(to), INT(&b), INT(&c), INT(&d), INT(&e), INT(&f), INT(&g), INT(&h));
    printf("%d %d %d %d %d %d %d %d %d\n", a, *to, b, c, d, e, f, g, h);

    __typeof__(x + 0) sum = 1;
    __typeof__(+x) plus = 2;
    __typeof__(sizeof(const int)) size = 4;
    sum++; plus++; size++;
    printf("%d %d %d\n", INT(&sum), INT(&plus), sum + plus + (int)size);

    __typeof__(keep) q = &b;
    *q = 21;
    printf("%d %d %d\n", PTR(&q), PTR((__typeof__(part.p) *)0), b);

    __typeof__(table) copy = {7, 8, 9};
    printf("%d %d %d\n", INT(&copy[1]), copy[2], (int)sizeof copy);
    const int own[3] = {1, 2, 3}; volatile int busy[2] = {4, 5};
    __typeof__(own) own2 = {6, 7, 8}; __typeof__(busy) busy2; __typeof__(copy) const more = {1, 1, 1};
    printf("%d %d %d %d %d\n", INT(&own2[1]), INT(&busy2[0]), INT(&more[2]), (int)sizeof own2, own2[2]);
    printf("%d %d %d %d %d\n", OF(table[1]), OF(*table), OF(whole.a), OF(part.a), OF(part.b));
    printf("%d %d %d %d\n", OF(x), OF(y), OF((const int){1}), OF((int){1}));
    printf("%d\n", fixed);
    printf("%d %d %d\n", _Generic((const int){1}, int: 1, default: 2), _Generic(x, int: 1, default: 2),
           _Generic(y, __typeof__(y): 1, default: 2));
    const Row row = {1, 2, 3};
    Row volatile row2 = {4};
    const char *name = "k";
    char *const names[2] = {"m", "n"};
    __typeof__(name) next = name;
    __typeof__(names) more_names = {"o", "p"};
    __typeof__(names[0]) third = names[1];
    next = "l";
    printf("%d %d %d %s %d %s %d %s\n", INT(&row[1]), INT(&row2[0]), TEXT(&next), next, TEXT(&more_names[0]),
           more_names[1], TEXT(&third), third);
    parameters(1, 2, table, &whole, &part);
    return 0;
}
