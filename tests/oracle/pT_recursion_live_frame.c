/* A call that may come back to its caller takes only the live part of the frame, so everything that is still needed
 * during and after it has to survive: locals, outer values of an expression, records passed or returned by value,
 * temporaries an argument points to, and a row of arguments, also one that starts at the lowest place of the frame. */
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

struct two { long a, b; };
struct five { long v[5]; };
struct node { int kind, line; struct node *l, *r; };

static struct node pool[4096];
static int used;
static jmp_buf out;

static long both(int n, long x);
static struct node *mk(int kind, int line, struct node *l, struct node *r);
static struct node *parse(int depth);
static long sum(const struct node *t);

/* the outer value waits in the frame while the inner call runs */
static long outer(int n, long x) { return n ? x * 3 + both(n - 1, x + 1) - x * both(n - 1 > 3 ? 3 : n - 1, x) : x; }
static long both(int n, long x) {
    long before = x * 7, got = outer(n, x);
    { long a = got ^ 5, b = before + a, c = a - b, d = c * 2; got += a + b + c + d; }
    { char text[40]; snprintf(text, sizeof text, "%ld", got % 1000); got += (long)strlen(text); }
    return got + before;
}

/* the third argument's place is the lowest one of the row */
static struct node *lowest(void) { return mk(1, 2, parse(2), parse(1)); }
static struct node *row(int depth) { struct node *l = parse(depth - 1); return mk(depth, depth * 2, l, parse(depth - 2)); }
static struct node *parse(int depth) {
    struct node *l = depth > 0 ? row(depth) : 0;
    if (depth > 2 && depth % 3 == 0) {
        int line = l->line, kind = l->kind;
        l = mk(kind, line, l, mk(line, kind, 0, parse(1)));
    }
    return l;
}
static struct node *mk(int kind, int line, struct node *l, struct node *r) {
    struct node *n = &pool[used++];
    n->kind = kind; n->line = line; n->l = l; n->r = r;
    return n;
}
static long sum(const struct node *t) { return t ? t->kind * 3 + t->line + 2 * sum(t->l) - sum(t->r) : 1; }

/* records: small and large, passed and returned by value, and a literal an argument points to */
static struct five turn(int n, struct five x, struct two y);
static struct two pair(int n, const struct five *p) {
    struct two q = { p->v[0] - n, p->v[4] + n };
    if (n) {
        struct five r = turn(n - 1, *p, q);
        q.a += r.v[1]; q.b -= r.v[3];
    }
    return q;
}
static struct five turn(int n, struct five x, struct two y) {
    x.v[n % 5] += y.a; x.v[(n + 2) % 5] ^= y.b;
    if (n) {
        struct two t = pair(n - 1, &(struct five){{ x.v[4], x.v[3], x.v[2], x.v[1], x.v[0] }});
        x = turn(n - 1, turn(n / 2, x, t), pair(n / 3, &x));
        x.v[0] += t.a - t.b;
    }
    return x;
}

/* two records that only the arguments hold, read by the callee through their addresses */
static struct five make(int n) { return (struct five){{ n, n * 2, n * 3, n * 4, n * 5 }}; }
static long last(struct five x, struct five y);
static long held(int n) {
    long s = n ? last(make(n), make(n - 1)) : 1;
    { long a = s, b = a * 3, c = b ^ 9, d = c + a, e = d * 5; s = (a + b + c + d + e) % 100003; }
    return s;
}
static long last(struct five x, struct five y) { return held((int)y.v[0]) + y.v[1] - y.v[2] * 9 + y.v[3] + y.v[4] * 11 + x.v[0] + x.v[1] * 2 + x.v[2] * 3 + x.v[3] * 5 + x.v[4] * 7; }

/* one block is cut where the array of another one has its middle */
static int blocks(int n) {
    int s = 0;
    if (n & 1) { long one = n; s += blocks(n - 1) + (int)one; }
    else if (n) { long one = n, two = one * 2, three = two + one; s += blocks(n - 1) + (int)(one + two + three); }
    { int v[12]; for (int i = 0; i < 12; i++) v[i] = i * n + s; for (int i = 0; i < 12; i++) s = (s * 5 + v[11 - i]) % 9973; }
    return s;
}

/* arguments of a variable list */
static double list(int n, ...) {
    va_list ap;
    double s = 0;
    va_start(ap, n);
    for (int i = 0; i < n; i++) s += i & 1 ? va_arg(ap, double) : va_arg(ap, int);
    va_end(ap);
    return s;
}
static double listed(int n) {
    double k = n * 0.5;
    if (n > 1) { double w = n; k += list(4, n, w * 2 + listed(n - 1), n + 1, w + listed(n - 2)); }
    return k;
}

/* a list whose length its initializer gives, with calls between the elements */
static int fill(int n) {
    int before = n + 1;
    int v[] = { n, n ? fill(n - 1) : 4, before, n > 2 ? fill(n - 3) : 5, n * 2 };
    int s = 0;
    for (unsigned i = 0; i < sizeof v / sizeof *v; i++) s = s * 3 % 10007 + v[i];
    return s + before;
}

/* an aligned object, an array whose length is known at run time, and a goto keep the plain frame */
static int aligned(int n) {
    _Alignas(64) char a[70];
    int bad = (int)((unsigned long)a & 63);
    a[0] = (char)n;
    if (n) bad += aligned(n - 1);
    { long b = bad + n, c = b * 2, d = c + b, e = d * 3, g = e - c; bad += g != 7 * b; }
    return bad + (a[0] != (char)n);
}
static int uneven;
static void aligned16(int n) {
    if (n) aligned16(n - 1);
    { _Alignas(16) char a[48]; a[n & 15] = 1; uneven += (int)((unsigned long)a & 15) + a[n & 15] - 1; }
}
static int sized(int n) {
    int a[n + 1], s = 0;
    for (int i = 0; i <= n; i++) a[i] = i;
    if (n) s = sized(n - 1);
    for (int i = 0; i <= n; i++) s += a[i] == i;
    return s;
}
static int jumps(int n) {
    int i = 0, s = 0;
again:
    if (i < 2 && n) { s += jumps(n - 1); i++; goto again; }
    return s + i + n;
}

/* a switch and a pointer to the function itself */
static int mixed(int n) {
    static int (*self)(int) = mixed;
    int s = 0;
    for (int i = 0; i < 2; i++)
        switch (n > 0 ? self(n - 2) & 3 : i) {
        case 0: { int t = n > 1 ? mixed(n - 2) : 1; { int u = t * 2; t += u; } s += t; } break;
        case 1: s += n; /* fall through */
        default: s += i * 5 + 1;
        }
    return s;
}

/* longjmp leaves many of these frames at once, and the one that waits still has its locals */
static int leave(int n) {
    int keep[3] = { n, n + 1, n + 2 };
    if (!n) longjmp(out, 7);
    return leave(n - 1) + keep[0] + keep[1] + keep[2];
}
static int jumped(int n) {
    volatile int a = n * 2;
    if (n) { int k = jumped(n - 1); a += k; }
    int r = setjmp(out);
    if (!r) return leave(n + 3);
    return a + r;
}

int main(void) {
    printf("%ld %ld\n", both(9, 2), outer(6, -3));
    struct node *t = parse(9), *u = lowest();
    printf("%ld %ld %d\n", sum(t), sum(u), used);
    struct five x = turn(6, (struct five){{ 1, 2, 3, 4, 5 }}, (struct two){ 6, 7 });
    printf("%ld %ld %ld %ld %ld\n", x.v[0], x.v[1], x.v[2], x.v[3], x.v[4]);
    printf("%.3f %d\n", listed(9), fill(9));
    aligned16(3);
    printf("%ld %d %d\n", held(8), blocks(9), uneven);
    printf("%d %d %d %d %d\n", aligned(5), sized(6), jumps(5), mixed(9), jumped(4));
    return 0;
}
