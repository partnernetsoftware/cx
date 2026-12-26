// covers: C99-6.3.2.1
/* An object declared with __typeof__ of a float has the width of a float, and a pointer declared so reads one. */
#include <stdio.h>
#include <stddef.h>

struct pair { float x; double y; };
static float table[3] = {1.5f, 2.5f, 3.5f};

static float half(float v) {
    __typeof__(v) copy = v / 2;
    return copy;
}

int main(void) {
    float f = 1.5f, *to = &f;
    double wide = 2.5;
    struct pair p = {4.5f, 5.5};
    __typeof__(f) a = 6.5f, more[2] = {7.5f, 8.5f}, *q = more;
    __typeof__(&f) b = table;
    __typeof__(to) c = &a;
    __typeof__(p.x) d = p.x;
    __typeof__(p.y) e = p.y;
    __typeof__(f + f) g = f + f;
    __typeof__(half(f)) h = half(f);
    __typeof__(f * wide) i = f * wide;
    static __typeof__(f) kept = 9.5f;
    q++; b++; b[1] += 1;
    printf("%d %d %d %d\n", sizeof a == sizeof(float), sizeof more == 2 * sizeof(float), sizeof d == sizeof(float),
           sizeof e == sizeof(double));
    printf("%d %d %d %d\n", sizeof g == sizeof(float), sizeof h == sizeof(float), sizeof i == sizeof(double),
           sizeof kept == sizeof(float));
    printf("%.2f %.2f %.2f %.2f %.2f\n", *q, *b, table[2], *c, d);
    printf("%.2f %.2f %.2f %.2f %.2f\n", e, g, h, i, kept);
    return 0;
}
