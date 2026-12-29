/* The enumeration of an operand comes from the declaration that is in sight, through casts, members, calls and blocks. */
#include <stdio.h>
#define IS(e, T) _Generic((e), T: 1, default: 0)
#if defined(__clang__)
#define NOT(e, T) (!IS(e, T))
#else
#define NOT(e, T) IS(e, T)
#endif
#define P(x) printf("%d%d%d ", IS(x, enum e *), IS(x, enum g *), IS(x, unsigned *))
#define V(x) printf("%d%d%d ", IS(x, enum e), IS(x, enum g), IS(x, unsigned))
enum { TOP = 4000000000u }; typedef enum { UP = 3000000000u } named; enum e { A, B }; enum g { C, D }; enum n { N = -1 };
typedef enum e E; typedef enum e *PE; typedef enum g *const CPG;
struct in { enum g g; enum e *p; }; struct out { struct in in, *next; enum e *t[2]; PE q; };
struct in i = {D, 0}; struct out o = {{C, 0}, &i, {0, 0}, 0}; struct out *op = &o;
enum e v = B, *table[3], **pp = table; enum g w = D; CPG cpg = &w; static enum e *sp = &v; unsigned u = 1;
static enum e *look(int k) { return &v + k; } static enum g **deep(void) { static enum g *q; return &q; } static struct in *rec(void) { return &i; }
enum e *(*fp)(int) = look; enum g one(void) { return D; } enum g (*gp)(void) = one;
int main(void) {
    enum e (*lr)[3] = 0; enum e *loc = &v, *const kept = &v; enum g row[2] = {C, D}; static enum g *st; E x = A; PE pe = &x; int k = 0;
    P(loc); P(kept); P(row); P(row + 1); P(&row[k]); P(st); P(&x); P(pe); P(pe + 1); P(sp); P(cpg); P(&*loc); P(&loc[1]); puts("");
    P(op->in.p); P(&op->in.g); P(op->next->p); P(&op->next->g); P(op->t[k]); P(op->t[1] + 1); P(op->q); P((*op).q); P(((struct in *)&i)->p); puts("");
    P(look(0)); P(*deep()); P(rec()->p); P(&rec()->g); P(fp(0)); P((*fp)(0)); P(table[k]); P(*pp); P(*table); P((enum g *)loc); P((enum e *)(void *)row); P((unsigned *)loc); puts("");
    P(((void)0, loc)); P(loc = &v); P(loc++); P(++loc); P(loc--); P(loc += 1); P(k ? loc : 0); P(k ? (void *)0 : loc); P(_Generic(k, int: loc, default: row)); puts("");
    V(x); V(*loc); V(loc[-1]); V(row[1]); V(op->in.g); V(rec()->g); V(one()); V(gp()); V((E)k); V((x)); V((k, w)); V(w = C); V(x++); V(--x); V(x += 1); puts("");
    V(x + 0u); V(+x); V(-x); V(~x); V(~~x); V(x << 1); V(x | w); V(k ? x : x); V(k ? x : u); V(u); V(u + x); V(*loc + 1); V(_Generic(k, int: w, default: x)); V((enum g){D}); puts("");
    printf("%d%d%d%d ", IS(TOP, unsigned), NOT(TOP, enum e), NOT(TOP, enum g), IS(!x, int)); printf("%d%d ", IS(UP, named), NOT(UP, enum g)); printf("%d%d ", IS(x == B, int), IS(x && w, int));
    { enum e { X = 7, Y }; enum e in = X, *ip = &in; P(ip); P(loc); V(in); V(x); V(*loc); P(&in); { enum g { Z }; enum g z = Z; P(&z); P(row); V(z); V(w); } }
    { enum other { O1 }; enum other *q = 0; printf("%d%d ", IS(q, enum other *), IS(q, enum e *)); } { enum more { M1 }; enum more *q = 0; printf("%d%d\n", IS(q, enum more *), IS(q, enum e *)); }
    printf("%d%d ", IS(lr, enum e (*)[3]), IS(lr, enum g (*)[3]));
    __typeof__(loc) t = 0; __typeof__(*row) y = C; __typeof__(op->q) r = 0; P(t); P(&y); P(r); V(y); P((__typeof__(w) *)0); P((__typeof__(&w))0); puts("");
    return 0; }
