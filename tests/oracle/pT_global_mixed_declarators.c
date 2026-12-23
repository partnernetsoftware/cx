/* Scalars, pointers and further arrays after the first array of one
 * file-scope declaration keep their type and initial value. */
#include <stdio.h>

double e1[1], d = 2.5, d2, d3[2] = { 1.5, 3.5 };
float f1[1], f = 1.5f, f2;
_Bool b1[1], b = 5, b2;
unsigned char u1[1], u = 300 - 1, u2;
signed char c1[1], c = -5, c2;
short s1[1], s = -7, s2;
unsigned short w1[1], w = 65535, w2;
unsigned n1[1], n = 4000000000u, n2;
int i1[2], i = -1, i2, i3[2][2] = { { 1, 2 }, { 3, 4 } }, i4[] = { 5, 6, 7 }, *ip = i1;
long long l1[1], l = 1LL << 40, l2;
char t1[] = "ab", t = 'c', t2[4] = "de", *p = "str", *q[2];
unsigned char *a1[1], *a, a2[3] = { 250, 251, 252 };
static int later[1], used;
static long total(void) { return used; }
static int used = 8;

int main(void) {
    printf("%g %g %d %d %d %d %d %u %d %lld %c %s\n", d, f, b, u, c, s, w, n, i, l, t, p);
    printf("%g %d %d %s %s %d %d %ld\n", d3[1], i3[1][0], i4[2], t1, t2, (int)sizeof i4, (int)sizeof t1, total());
    d2 = d * 3; f2 = f * 3; b2 = u; u2 = 200; c2 = -100; s2 = -30000; w2 = 65000; n2 = n / 2; i2 = -9; l2 = l + 1;
    u2 += 100; w2 += 1000; c2 -= 100;
    a = a2; a++; q[1] = p + 1; ip[1] = 6;
    printf("%g %g %d %d %d %d %d %u %d %lld\n", d2, f2, b2, u2, c2, s2, w2, n2, i2, l2);
    printf("%d %d %s %d %d %d %d\n", *a, a[1], q[1], i1[1], (int)sizeof u2, (int)sizeof w2, n2 > -1);
    return 0;
}
