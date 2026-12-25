/* CX extension, not C99: 7.13.1.1p4 allows setjmp only in the forms of pC_setjmp_standard_forms.c. */
/* The result of setjmp is stored through an address that was computed before it was called. The memory of that address is
 * used again before longjmp comes back, so it has to be kept with the call. */
#include <stdio.h>
#include <setjmp.h>
/* The result goes to an object with a name first: setjmp in a store to an element, a member or through a pointer is refused
 * (tools/check-setjmp-forms.cx). */
#define STORE(x, v) do { int r_ = (v); x = r_; } while (0)
struct R { int a; long m; short s[3]; struct { int in; } n; };
static jmp_buf jb, jbs[2]; static int gv, ga[4]; static long gl; static struct R gr; static short gs; static double gd;
static int id(int x) { return x; }
static int idx(void) { return 1; }
static struct R *rp(void) { return &gr; }
static void go(int v) { longjmp(jb, v); }
#define T(name, ...) static int name(int k) { volatile int once = 0; (void)k; (void)once; __VA_ARGS__ }
T(t01, int v = 0; if (!(v = setjmp(jb))) longjmp(jb, 4); return v; )
T(t02, int v; v = setjmp(jb); if (v < 3) longjmp(jb, v + 1); return v; )
T(t03, gv = setjmp(jb); if (!gv) longjmp(jb, 7); return gv; )
T(t04, STORE(ga[k], setjmp(jb)); if (!ga[1]) longjmp(jb, 8); return ga[1]; )
T(t05, STORE(gr.a, setjmp(jb)); if (!gr.a) go(9); return gr.a; )
T(t06, struct R r; struct R *p = &r; STORE(p->m, setjmp(jb)); if (!p->m) go(10); return (int)r.m; )
T(t07, int a[3]; STORE(a[idx()], setjmp(jb)); if (!a[1]) go(11); return a[1]; )
T(t08, STORE(rp()->s[idx()], setjmp(jb)); if (!gr.s[1]) go(12); return gr.s[1]; )
T(t09, static int s; s = setjmp(jb); if (!s) go(13); return s; )
T(t10, long l; l = setjmp(jb); if (l == 0) go(-14); return (int)l; )
T(t11, double d; d = setjmp(jb); if (d == 0) go(15); return (int)d; )
T(t12, short s; char c; unsigned long u; s = c = setjmp(jb); u = s; if (!u) go(16); return (int)u + c; )
T(t13, int v, w; v = w = setjmp(jb); if (!v) go(17); return v * 100 + w; )
T(t14, int v = setjmp(jb); if (!v) go(18); return v; )
T(t15, (void)setjmp(jb); if (!once) { once = 1; go(19); } return once; )
T(t16, setjmp(jb); if (once < 3) { once++; go(19); } return once; )
T(t17, if (0 == setjmp(jb)) go(3); return 20; )
T(t18, if (0 != setjmp(jb)) return 21; go(3); return -1; )
T(t19, if (!setjmp(jb)) go(3); else return 22; return -1; )
T(t20, int v; while ((v = setjmp(jb)) < 5) go(v + 1); return v; )
T(t21, int v; for (; (v = setjmp(jb)) != 6;) longjmp(jb, v + 2); return v; )
T(t22, int v; switch (v = setjmp(jb)) { case 0: go(23); case 23: return v; default: return -1; } )
T(t23, int v; if ((v = setjmp(jb)) == 0) go(24); return v; )
T(t24, int v; if (0 == (v = setjmp(jb))) go(25); return v; )
T(t25, int v = 1; v += setjmp(jb); if (!once) { once = 1; go(26); } return v > 1; )
T(t26, int v; v = setjmp(jbs[idx()]); if (!v) longjmp(jbs[1], 27); return v; )
T(t27, int v; int *p = &v; STORE(*p, setjmp(jb)); if (!v) go(28); return v; )
T(t28, int v; int *p = &v; int **q = &p; STORE(**q, setjmp(jb)); if (!*p) go(29); return v; )
T(t29, int a[2][3]; STORE(a[id(1)][id(2)], setjmp(jb)); if (!a[1][2]) go(id(id(30))); return a[1][2]; )
T(t30, int v; v = (int)setjmp(jb); if (!v) { char b[k + 40]; b[0] = 3; go(b[0] + 28); } return v; )
T(t31, int v; v = (setjmp(jb)); if (!v) go(32); return v; )
T(t32, int v; v = setjmp(jb) ? 33 : 0; if (!v) go(5); return v; )
T(t33, int v; v = setjmp(jb) == 0; if (v) go(5); return 34 + v; )
T(t34, int v; v = !setjmp(jb); if (v) go(5); return 35 + v; )
T(t35, int v; unsigned char u; u = (v = setjmp(jb)) != 0; if (!u) go(36); return v + u - 1; )
T(t36, int v; if ((v = setjmp(jb)) && v > 2) return v; go(37); return -1; )
T(t37, STORE(gr.n.in, setjmp(jb)); if (!gr.n.in) go(38); return gr.n.in; )
T(t38, int v; (v) = setjmp(jb); if (!v) go(39); return v; )
T(t39, int v; v = 2, v = setjmp(jb); if (!v) go(40); return v; )
T(t40, gs = setjmp(jb); gl = gs; if (!gl) go(70000); return gs; )
T(t41, _Bool b; b = setjmp(jb); if (!b) go(2); return 41 + b; )
T(t42, gd = setjmp(jb); if (gd < 1) go(43); return (int)gd; )
/* 'volatile once' is set between the calls: it keeps its new value */
T(t43, int a[k + 3]; a[idx()] = 0; STORE(ga[k + 1], setjmp(jb)); if (!ga[2]) go(44); return ga[2] + a[1]; )
T(t44, int n = k + 1; int a[n]; { long b[n + 1]; b[0] = 0; STORE(a[idx()], setjmp(jb)); if (!a[1]) go(id(45)); return a[1] + (int)b[0]; } )
T(t45, _Alignas(64) int a[4]; STORE(a[idx()], setjmp(jb)); if (!a[1]) go(46); return a[1] + (int)((unsigned long)a % 64); )
T(t46, int v; if (0 == setjmp(jb)) { volatile int x = id(id(3)) + id(4); go(x); } v = 47; return v; )
T(t47, volatile int n = 0; STORE(gr.s[idx()], setjmp(jb)); while (n < 7) { n++; go(n * 7); } return gr.s[1]; )
T(t48, int v; { int pad[20]; pad[3] = 1; v = pad[3]; } STORE(gr.n.in, setjmp(jb)); if (!gr.n.in) { int q[30]; for (int i = 0; i < 30; i++) q[i] = i; go(q[29] + 21); } return gr.n.in; )
T(t49, long r[2]; r[k] = 5; STORE(*(r + idx()), setjmp(jb)); if (!r[1]) go(id(id(id(51)))); return (int)r[1]; )
T(t50, int r = id(1) + id(2) * (id(3) + id(4) * (id(5) + (id(6) == setjmp(jb)))); if (!once) { once = 1; go(id(6)); } return r; )
static int run(int i) {
    switch (i) {
    case 1: return t01(1);
    case 2: return t02(1);
    case 3: return t03(1);
    case 4: return t04(1);
    case 5: return t05(1);
    case 6: return t06(1);
    case 7: return t07(1);
    case 8: return t08(1);
    case 9: return t09(1);
    case 10: return t10(1);
    case 11: return t11(1);
    case 12: return t12(1);
    case 13: return t13(1);
    case 14: return t14(1);
    case 15: return t15(1);
    case 16: return t16(1);
    case 17: return t17(1);
    case 18: return t18(1);
    case 19: return t19(1);
    case 20: return t20(1);
    case 21: return t21(1);
    case 22: return t22(1);
    case 23: return t23(1);
    case 24: return t24(1);
    case 25: return t25(1);
    case 26: return t26(1);
    case 27: return t27(1);
    case 28: return t28(1);
    case 29: return t29(1);
    case 30: return t30(1);
    case 31: return t31(1);
    case 32: return t32(1);
    case 33: return t33(1);
    case 34: return t34(1);
    case 35: return t35(1);
    case 36: return t36(1);
    case 37: return t37(1);
    case 38: return t38(1);
    case 39: return t39(1);
    case 40: return t40(1);
    case 41: return t41(1);
    case 42: return t42(1);
    case 43: return t43(1);
    case 44: return t44(1);
    case 45: return t45(1);
    case 46: return t46(1);
    case 47: return t47(1);
    case 48: return t48(1);
    case 49: return t49(1);
    case 50: return t50(1);
    }
    return 0;
}
int main(void) {
    for (int i = 1; i <= 50; i++) { printf("%d:", i); fflush(stdout); printf("%d\n", run(i)); }
    return 0;
}
