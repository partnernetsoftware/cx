/* A file-scope record with a float or double array member takes integer and
 * floating constants for its elements. */
#include <stdio.h>

struct Pair { float f[2]; int n; };
static struct { float f[3]; int n; } a = { { 1, 2, 3 }, 4 };
static struct { char c; double d[2]; char e; } b = { 1, { 1, -0.1 }, 2 };
static struct { float f[4]; double d[3]; } c = { { [2] = 5, 0.5f }, { 1.0 / 3, 2 * 3, -(4 + 1) } };
static struct Pair list[2] = { { { 1, 2 }, 3 }, { { 4, 5.5f }, 6 } };
static struct { float f[2]; int n; } flat = { 16777217, 2.5, 3 };
static struct { int i[2]; float f[2]; short s[2]; _Bool k[2]; } mix = { { 1, 2 }, { 3, 4 }, { 5, 6 }, { 7, 0 } };

int main(void) {
    printf("%.1f %.1f %.1f %d\n", a.f[0], a.f[1], a.f[2], a.n);
    printf("%d %.17g %.17g %d\n", b.c, b.d[0], b.d[1], b.e);
    printf("%.1f %.1f %.1f %.17g %.1f %.1f\n", c.f[1], c.f[2], c.f[3], c.d[0], c.d[1], c.d[2]);
    printf("%.1f %d %.1f %.1f %d\n", list[0].f[1], list[0].n, list[1].f[0], list[1].f[1], list[1].n);
    printf("%.1f %.1f %d\n", flat.f[0], flat.f[1], flat.n);
    printf("%d %.1f %.1f %d %d %d\n", mix.i[1], mix.f[0], mix.f[1], mix.s[1], mix.k[0], mix.k[1]);
    return 0;
}
