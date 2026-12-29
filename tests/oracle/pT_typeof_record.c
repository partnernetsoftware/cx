/* typeof of a structure or a union: of an object, of a type name and of an expression. */
#include <stdio.h>

struct point { int x, y; };
typedef union { float f; unsigned u; } word;
#define SWAP(a, b) do { __typeof__(a) hold = (a); (a) = (b); (b) = hold; } while (0)

struct point origin = {1, 2};
extern __typeof__(origin) corner;
__typeof__(origin) corner = {3, 4}, *to_corner = &corner, row[2] = {{5, 6}, {7, 8}};
static const __typeof__(row[0]) fixed = {9, 10};
typedef __typeof__(*to_corner) place;
struct holder { __typeof__(struct point) at; __typeof__(origin) *next; word w; };

static __typeof__(origin) moved(__typeof__(origin) p, __typeof__(fixed) *by) {
    __typeof__(p) q = {p.x + by->x, p.y + by->y};
    return q;
}

int main(void) {
    struct point a = {11, 12}, b = {13, 14};
    word u = {1.0f}, v = {2.0f};
    int i = 1, j = 2;
    SWAP(a, b);
    SWAP(u, v);
    SWAP(i, j);
    struct holder h = {{15, 16}, &a, {4.0f}};
    __typeof__(h.at) copy = h.at;
    place c = moved(row[1], &fixed);
    __typeof__(fixed) *p = &fixed;
    printf("%d %d %d %d %d %d\n", a.x, a.y, b.x, b.y, i, j);
    printf("%g %g %d %d %d %d\n", u.f, v.f, copy.x, h.next->y, c.x, c.y);
    printf("%d %d %d\n", (int)sizeof(__typeof__(row)), (int)sizeof(__typeof__(u)), ((__typeof__(a)){17, 18}).y);
    printf("%d %d\n", _Generic(p, const struct point *: 1, struct point *: 2, default: 3), corner.x + to_corner->y);
    return 0;
}
