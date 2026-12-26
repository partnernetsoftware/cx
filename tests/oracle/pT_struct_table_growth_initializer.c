/* A function type first named inside an initializer adds a record to the compiler's table. The table may grow
 * while the members of the object are still being read. */
#include <stdio.h>

typedef char t0; typedef short t1; typedef int t2; typedef long t3; typedef float t4;
typedef double t5; typedef unsigned char t6; typedef unsigned short t7; typedef unsigned t8; typedef void *t9;
struct pair { long a, b; int d[2]; struct { short x, y; } e; unsigned bits : 5; long last; };

#define TEN(M, n) M(n##0) M(n##1) M(n##2) M(n##3) M(n##4) M(n##5) M(n##6) M(n##7) M(n##8) M(n##9)
#define HUNDRED(M, n) TEN(M, n##0) TEN(M, n##1) TEN(M, n##2) TEN(M, n##3) TEN(M, n##4) \
                      TEN(M, n##5) TEN(M, n##6) TEN(M, n##7) TEN(M, n##8) TEN(M, n##9)
#define TYPE(n) typedef struct { int a##n; } type##n;
HUNDRED(TYPE, 1) HUNDRED(TYPE, 2) HUNDRED(TYPE, 3) HUNDRED(TYPE, 4)

static int check(const struct pair *p) {
    return p->a != 1 || p->b != 2 || p->d[0] != 3 || p->d[1] != 1 || p->e.x != 5 || p->e.y != 6 ||
           p->bits != 1 || p->last != 8;
}

#define LOCAL(m, n) { struct pair v = { (long (*)(long, t##m, t##n))p != 0, 2, { 3, (int (*)(int, t##m, t##n))p != 0 }, \
                                        { 5, 6 }, (char (*)(t##m, t##n))p != 0, 8 }; bad += check(&v); }
#define ROW(m) LOCAL(m, 0) LOCAL(m, 1) LOCAL(m, 2) LOCAL(m, 3) LOCAL(m, 4) \
               LOCAL(m, 5) LOCAL(m, 6) LOCAL(m, 7) LOCAL(m, 8) LOCAL(m, 9)

int main(void) {
    int bad = 0;
    int (*p)(const struct pair *) = check;
    ROW(0) ROW(1) ROW(2) ROW(3) ROW(4) ROW(5) ROW(6) ROW(7) ROW(8) ROW(9)
    printf("%d\n", bad);
    return 0;
}
