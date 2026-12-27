/* The value of a call has the type that the function or the function pointer is declared with, long long too, and a
 * bit-field of long long that fits in int is an int in an operation. */
#include <stdio.h>
#define K(e) _Generic((e), int: "i", unsigned: "u", long: "l", unsigned long: "ul", long long: "ll", unsigned long long: "ull", char: "c", signed char: "sc", default: "?")
#define S(e) puts(#e " " ); puts(K(e))
typedef long long wide; typedef long long (*get)(void); get named; typedef long long fn(void); typedef long (*lp)(void); typedef long long (*llp)(int);
long long a(void) { return 1; } long b(void) { return 1; } long long c(int x) { return x; } unsigned long long d(void); signed char e(void) { return 1; } char h(long long x) { return x; }
wide w(void) { return 1; } long long *pp(long long *p) { return p; } long k(long long x) { return x; } static long long st(void) { return 1; }
long long (*ga)(void) = a; long (*gb)(void) = b; unsigned long long (*gd)(void) = d; static long long (*gs)(void) = st; long (*gk)(long long) = k; wide (*gw)(void) = w;
unsigned long long d(void) { return 1; }
struct r { long long (*f)(void); long (*g)(long long); lp l; llp ll; long long x; long y; long long q : 40; unsigned long long z : 5; };
struct r sr = { a, k, b, c, 1, 1, 1, 1 };
static void par(long long (*pa)(void), long (*pb)(long long), lp pl, llp pll, fn *pf, struct r *s) {
    S(pa()); S((*pa)()); S(pb(1)); S(pl()); S(pa() + pb(1)); S(pb(1) + 1); S(s->x + 1); S(s->y + 1);
}
int main(void) {
    long long (*la)(void) = a; long (*lb)(long long) = k; static long long (*ls)(void) = a; signed char (*le)(void) = e; char (*lh)(long long) = h; long long (*row)[3] = 0; long (*lrow)[3] = 0;
    long long (*arr[2])(void) = { a, a }; wide (*lw)(void) = w; long long v = 1; int z = 1; long y = 1;
    S(a()); S((a)()); S((*a)()); S(b()); S(b() + 1); S(c(1)); S(d()); S(e()); S(h(1)); S(w()); S(st()); S(*pp(&v)); S(k(1)); S(k(v)); S(k(v) + b());
    S(la()); S((*la)()); S(lb(v)); S(ls()); S(le()); S(lh(v)); S(arr[0]()); S(arr[z]()); S((*arr[0])()); S(lw()); S((*row)[1]); S((*lrow)[1]); S((*lrow)[v]); S(row[0][1]); S(la() + y);
    S(ga()); S(gb()); S(gd()); S(gs()); S(gk(v)); S(gw()); S((*ga)()); S(gb() + y); S(z ? ga() : y); S(z ? gb() : y); S(z ? z ? v : y : y); S(z ? z ? y : y : z ? y : z);
    S(sr.x); S(sr.y); S(sr.z + y); S(sr.z + 1); S(sr.x + sr.y);
    /* the pointer itself has one type, however it is declared */
#define SAME(e, t) _Generic((e), __typeof__(t): 1, default: 0)
    printf("same %d%d%d%d%d\n", SAME(la, named), SAME(ga, named), SAME(arr[1], named), SAME(&la, &named), SAME(z ? la : ga, named));
    par(a, k, b, c, a, &sr); return 0;
}
