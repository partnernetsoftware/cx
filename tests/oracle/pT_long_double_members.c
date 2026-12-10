#include <stdio.h>

union Number { unsigned long integer; long double real; };
typedef struct { char first; long double x; char last; } Record;
static union Number global = {.real = 17.75L};
static Record table[] = {{1, -12.75L, 2}, {3, 20.5L, 4}};

static void convert(union Number *n) {
    n->integer = (unsigned int)n->real;
}

int main(void) {
    union Number n;
    Record r = {5, 40.5L, 6};
    n.real = 42.75L;
    convert(&n);
    unsigned long a = (unsigned long)global.real;
    long b = (long)table[0].x;
    unsigned long c = (unsigned long)9223372036854775811.0L;
    long double old = r.x++;
    r.x *= 2.0L;
    printf("%zu %zu %ld %lu %lu %ld %lu\n", sizeof n, sizeof r,
           (long)((char *)&r.x - (char *)&r), n.integer, a, b, c);
    printf("%.2Lf %.2Lf %d %d %.2Lf\n", old, r.x, r.first, r.last, table[1].x);
    return 0;
}
