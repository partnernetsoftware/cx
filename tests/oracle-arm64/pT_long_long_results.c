/* long and long long have the same width and are different types: an operation on operands of 64 bits
 * gives long long when one of them is long long (C99 6.3.1.8), and a shift has the type of its left operand. */
#include <stdio.h>

#define KIND(e) _Generic((e), int: "i", unsigned: "u", long: "l", unsigned long: "ul", \
                         long long: "ll", unsigned long long: "ull", default: "?")
#define SHOW(e) puts(KIND(e))

typedef long long wide;
struct inner { long long c[2]; };
struct box { long long a; long b; unsigned long long u; long long row[3]; long long *to; struct inner in; union { long long x; }; long long f : 3; };

long long give(void) { return 5; }
unsigned long long give_unsigned(void) { return 5; }
long give_long(void) { return 5; }
wide give_named(void) { return 5; }
long long *place(long long *p) { return p; }
struct box *same(struct box *p) { return p; }

int i = 1; unsigned u = 1; short s = 1; char c = 1;
long l = 1; unsigned long ul = 1; long long ll = 1; unsigned long long ull = 1;

#define PAIR(a, b) do { printf("%s %s: ", #a, #b); \
    printf("%s %s %s %s %s ", KIND(a + b), KIND(a - b), KIND(a * b), KIND(a / b), KIND(a % b)); \
    printf("%s %s %s %s %s %s ", KIND(a & b), KIND(a | b), KIND(a ^ b), KIND(a << b), KIND(a >> b), KIND(i ? a : b)); \
    printf("%s %s %s\n", KIND(a < b), KIND(a == b), KIND(a && b)); } while (0)
#define ROW(a) do { PAIR(a, i); PAIR(a, u); PAIR(a, s); PAIR(a, c); PAIR(a, l); PAIR(a, ul); PAIR(a, ll); PAIR(a, ull); } while (0)
#define ONE(a) do { printf("%s: ", #a); \
    printf("%s %s %s %s ", KIND(-a), KIND(+a), KIND(~a), KIND(!a)); \
    printf("%s %s %s %s ", KIND(a), KIND((a)), KIND((i, a)), KIND((i, a + a))); \
    printf("%s %s %s %s ", KIND(a + 1), KIND(a + 1L), KIND(a + 1LL), KIND(1ULL + a)); \
    printf("%s %s %s\n", KIND(-(a + 1) * 2), KIND(1 << a), KIND(sizeof a + a)); } while (0)

static void operators(void) {
    ROW(i); ROW(u); ROW(s); ROW(c); ROW(l); ROW(ul); ROW(ll); ROW(ull);
    ONE(i); ONE(u); ONE(l); ONE(ul); ONE(ll); ONE(ull);
}

static void objects(struct box *p, long long *q, wide w, const long long k) {
    struct box o = { 1, 2, 3, { 4, 5, 6 }, 0, { { 7, 8 } }, { 9 }, 1 };
    long long m[2][3] = { { 1, 2, 3 }, { 4, 5, 6 } }, a = 1;
    long n[3] = { 1, 2, 3 }, *t = n, b = 1;
    long long (*f)(void) = give;
    long (*fl)(void) = give_long;
    volatile long long v = 1;
    int z = 1;
    o.to = q;
    SHOW(o.a); SHOW(o.b); SHOW(o.u); SHOW(o.row[z]); SHOW(o.to[0]); SHOW(*o.to); SHOW(o.in.c[1]); SHOW(o.x); SHOW(o.f + b); SHOW(o.f + 1);
    SHOW(p->a); SHOW(p->b); SHOW(p->u); SHOW(p->row[1]); SHOW(*p->row); SHOW(p->in.c[z]); SHOW((*p).a);
    SHOW(q[0]); SHOW(q[z]); SHOW(*q); SHOW(*(q + 1)); SHOW(*&a); SHOW(m[1][z]); SHOW(*m[1]); SHOW(**m);
    SHOW(n[a]); SHOW(t[a]); SHOW(*t); SHOW(m[b][0]); SHOW(t[q[0] - q[0]]);
    SHOW(w); SHOW(w + b); SHOW(k); SHOW(k + 1); SHOW(v); SHOW(v + 1);
    SHOW(give()); SHOW(give_unsigned()); SHOW(give_long()); SHOW(give_named()); SHOW(f()); SHOW((*f)()); SHOW(fl());
    SHOW(*place(q)); SHOW(place(q)[0]); SHOW(same(p)->a); SHOW(same(p)->b); SHOW(same(p)->row[1]);
    SHOW(give() + b); SHOW(give_long() + b); SHOW(b + give()); SHOW(-give()); SHOW(p->a + p->b); SHOW(p->b + p->b);
    SHOW(a = 1); SHOW(a = b); SHOW(b = a); SHOW(a += 1); SHOW(b += a); SHOW(a <<= 1); SHOW(b >>= a); SHOW(z = a);
    SHOW(o.a = 1); SHOW(o.b = a); SHOW(p->a = z); SHOW(p->a += b); SHOW(p->b |= a); SHOW(*q = b); SHOW(q[1] ^= 1); SHOW(*t = a);
    SHOW(++a); SHOW(a++); SHOW(--b); SHOW(b--); SHOW(o.a++); SHOW(--p->a); SHOW(p->b++); SHOW(++*q); SHOW((*q)--); SHOW(q[0]++); SHOW(t[0]--);
}

static void nested(struct box *p, long long *q, long *t, int z) {
    typedef long long inside;
    inside h = 1;
    wide k = 1, *kp = &k;
    long long a = 1, x[4] = { 0 };
    long b = 1;
    SHOW((long long)b); SHOW((long)a); SHOW((long)a + b); SHOW((long long)z * z); SHOW((long)a * (long)a);
    SHOW((long)(a + a)); SHOW((wide)z + z); SHOW((unsigned long)a - b); SHOW((long)-a); SHOW(-(long)a); SHOW((long)*q); SHOW((long)a++);
    SHOW((q + 1) - q); SHOW(q - q); SHOW((q + a) - q); SHOW(q - q + b); SHOW(q - q + a); SHOW(a + (q - q)); SHOW(&x[a] - x); SHOW(&x[a] - &x[0] - b);
    SHOW(z ? a : z); SHOW(z ? z : a); SHOW(z ? b : z); SHOW(z ? b : b); SHOW(z ? z ? b : a : b); SHOW(z ? b : z ? z : a); SHOW(a ? b : z);
    SHOW((z ? a : b) + 1); SHOW((a > b) + b); SHOW((a && b) + b); SHOW((a == b) + a); SHOW((a == b) + b); SHOW(!a + b); SHOW(b + (a, b)); SHOW(b + (b, a));
    SHOW(b << a); SHOW(a << b); SHOW(b << a << a); SHOW((b << a) + a); SHOW(z << a); SHOW(b >> a & b); SHOW(b | a >> b);
    SHOW(sizeof(long long) * b); SHOW(sizeof a + b); SHOW(sizeof(a) * a); SHOW(sizeof *q + b); SHOW(sizeof -a + b);
    SHOW(t[a] + b); SHOW(t[a + a] * 2); SHOW(b + 'a'); SHOW(a + 'a'); SHOW(b + 0x1e + 1); SHOW(0x1eLL + b); SHOW(1l + 1l); SHOW(1ll + 1); SHOW(1 + 1LL); SHOW(1ul + 1ll);
    SHOW(p->row[z] - b); SHOW(b - p->row[z]); SHOW(((((a)))) * ((b))); SHOW(- -a); SHOW(~-+b);
    SHOW(a + b + b + b + b + b); SHOW(b + b + b + b + b + b); SHOW(b * b + b * a - b % 3);
    __typeof__(a + a) d = 0; __typeof__(b + a) e = 0; __typeof__(b + b) g = 0;
    typedef signed char tiny;
    tiny sc = 1;
    puts(_Generic(sc, char: "char", signed char: "signed char", default: "?"));
    puts(_Generic(&k, long *: "long *", long long *: "long long *", default: "?"));
    SHOW(h); SHOW(h * b); SHOW(*kp + b); SHOW(-k); SHOW(d); SHOW(e); SHOW(g); SHOW(&d == &a);
    printf("%d %lld\n", (int)sizeof(a + b), a + b);
}

int main(void) {
    long long q[2] = { 1, 2 };
    long t[3] = { 1, 2, 3 };
    struct box o = { 1, 2, 3, { 4, 5, 6 }, q, { { 7, 8 } }, { 9 }, 1 };
    operators();
    objects(&o, q, 1, 1);
    nested(&o, q, t, 1);
    return 0;
}
