/* An enumeration is a type of its own: it fits its integer type, but no other enumeration (C99 6.7.2.2p4). */
#include <stdio.h>
#define IS(e, T) _Generic((e), T: 1, default: 0)
#if defined(__clang__)
#define NOT(e, T) (!IS(e, T))
#else
#define NOT(e, T) IS(e, T)
#endif
enum e { A, B }; enum g { C, D }; enum n { N = -1 }; typedef enum e E; typedef enum { F } untagged; typedef enum { H } other;
enum later; enum later *early; enum later { L };
struct s { enum e m; const enum e k; enum e a[2]; enum g b : 3; E t; };
enum e v; const enum e cv; enum e *p; const enum e *pc; enum e *const *pcp; enum e **pp; enum g *g; enum n *n; untagged *u; other *o;
unsigned *up; const unsigned *cu; int *i; enum e arr[3]; enum e (*rows)[3]; enum e m[2][3];
enum e f(void) { return B; } enum e f1(enum e x) { return x; } void f2(const enum e *x) {} void f3(enum g *x) {}
#define P(x) printf("%d%d%d%d%d%d%d ", IS(x, enum e *), IS(x, const enum e *), IS(x, unsigned *), IS(x, const unsigned *), IS(x, enum g *), IS(x, enum n *), IS(x, int *))
#define PC(x) printf("%d%d%d%d%d%d%d ", IS(x, enum e *), IS(x, const enum e *), IS(x, unsigned *), IS(x, const unsigned *), NOT(x, enum g *), IS(x, enum n *), IS(x, int *))
#define Q(x) printf("%d%d%d%d%d ", IS(x, enum e *), IS(x, const enum e *), IS(x, const unsigned *), IS(x, const enum g *), IS(x, enum g *))
#define V(x) printf("%d%d%d%d%d ", IS(x, enum e), IS(x, unsigned), IS(x, enum g), IS(x, int), IS(x, enum n))
enum b { BIG = 3000000000u, SMALL = 1 };
struct s s = {A, B, {A, B}, D, B}; const struct s *cs = &s;
int main(void) {
    P(p); Q(pc); Q(cu); P(g); P(n); P(&v); Q(&cv); P(arr); P(&arr[1]); puts("");
    P(&s.m); Q(&s.k); P(s.a); P(&s.t); Q(&cs->m); Q(cs->a); P(*pp); P(*pcp); P(m[1]); PC(1 ? p : up); PC(1 ? up : p); P(1 ? 0 : p); puts("");
    V(v); V(cv); V(A); V(s.m); V(s.t); V((enum e)1); V((enum g)1); V(f()); V(f1(B)); V(+v); V((v, v)); V(1 ? v : v); V(1 ? v : 1u); V(v = B); V(v++); V(*p); V(*pc); puts("");
    printf("%d%d%d ", IS(pp, enum e **), IS(pp, unsigned **), IS(pp, enum g **));
    printf("%d%d%d ", IS(rows, enum e (*)[3]), IS(rows, unsigned (*)[3]), IS(rows, enum g (*)[3]));
    printf("%d%d%d ", IS(f, enum e (*)(void)), IS(f, unsigned (*)(void)), IS(f, enum g (*)(void)));
    printf("%d%d%d ", IS(f1, enum e (*)(enum e)), IS(f1, unsigned (*)(unsigned)), IS(f1, enum e (*)(enum g)));
    printf("%d%d%d ", IS(f2, void (*)(const enum e *)), IS(f2, void (*)(const unsigned *)), IS(f3, void (*)(enum e *)));
    printf("%d%d%d %d%d%d\n", IS(u, untagged *), IS(u, other *), IS(o, other *), IS(early, enum later *), IS(early, enum e *), IS(early, unsigned *));
    printf("%d%d%d ", IS((E *)0, enum e *), IS((const E *)0, const enum e *), IS((__typeof__(v) *)0, enum g *));
    { enum e { X, Y }; enum e *inner = 0; printf("%d%d %d\n", IS(inner, enum e *), IS(p, enum e *), IS(inner, __typeof__(p))); }
    enum e *back = up; unsigned *forth = p; enum g *across = p; int *sign = p; printf("%d\n", !back + !forth + !across + !sign);
    printf("%d%d%d%d\n", IS(BIG, unsigned), IS(BIG, enum b), NOT(BIG, enum e), IS(BIG, int));
    return s.b != D; }
