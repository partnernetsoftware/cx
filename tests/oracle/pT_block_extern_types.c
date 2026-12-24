/* C99 6.2.2p4: an extern declaration in a block names the file-scope object with its full type. */
#include <stdio.h>
double d = 2.5; float f = 9; double da[3] = {1, 2, 3}; float fa[4] = {1, 2, 3, 4}; float *fp = &f; double *dp = &d;
_Bool b = 1; signed char sc = -3; unsigned short us = 65535; short sh = -2; unsigned char uca[3] = {250, 251, 252}; long long l = -5; unsigned long long ul = 1ull << 63; char *s = "hey"; struct P { float x; double y; int b : 3; } st = {1.5f, 2.5, -2}; struct P *sp; int m[4] = {1, 2, 3, 6}; char str[4] = "abc";
static double take(double x, float y) { return x + y; }
static void a(void) { extern double d; extern float f; d += 1; f *= 2; d++; --f; printf("%g %g %g %g %d %d\n", d, f, d * f, -d, d > f, !d); f = d; d = f / 4; printf("%g %g %g\n", f, d, take(d, f)); d = 2.5; f = 9; }
static void b_(void) { extern double da[3]; extern float fa[4]; int i = 1; printf("%g %g %g %g\n", da[i], da[2] * 2, fa[i], fa[3] + 1); da[i] += 0.5; printf("%g %d\n", da[1], (int)sizeof da); }
static void c(void) { extern float *fp; extern double *dp; printf("%g %g %g\n", *fp, dp[0] + 1, *dp * *fp); *fp = 3; printf("%g\n", *fp); }
static void e(void) { extern _Bool b; extern signed char sc; extern unsigned short us; extern short sh; extern unsigned char uca[3]; extern long long l; extern unsigned long long ul; printf("%d %d %d %d %d %lld %llu %d\n", b, sc >> 1, us + 1, sh >> 1, uca[1] + uca[2], l >> 1, ul >> 1, l < 0); b = 7; sc = 200; us++; sh--; printf("%d %d %d %d\n", b, sc, us, sh); }
static void g(void) { extern char *s; extern struct P st; extern struct P *sp; extern int m[4]; extern char str[4]; printf("%s %c %g %g %d %g %d %d %s\n", s, s[1], st.x, st.y, st.b, sp->y * 2, m[3], (int)sizeof m, str); }
static double h(void) { extern double d; return d; }
static float k(void) { extern float f; return f ? f : 1; }
static void n(void) { extern double d, dd2; extern float f; double x = d; float y = f; int z = d; d = 7; printf("%g %g %d %g %g %g\n", x, y, z, d, dd2, 1 ? d : 0); }
double dd2 = 8.25;
int main(void) { sp = &st; a(); b_(); c(); e(); g(); printf("%g %g\n", h(), k()); n(); return 0; }
