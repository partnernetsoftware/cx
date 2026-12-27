/* C99 6.3.2.1p3: an array that is the operand of sizeof or & keeps its type. In an arm of ?:, after a comma, as the
 * result of a statement expression and on the right of = it is a pointer. Parentheses and _Generic change nothing. */
#include <stdio.h>
#include <stddef.h>

struct rec { int a; char b; };
struct holder { char x; int n[5]; short t[2][3]; struct rec r[3]; char s[4]; int *p[6]; };
typedef int five[5];

static int gi[5] = {10, 11, 12, 13, 14};
static short gs[2][3] = {{1, 2, 3}, {4, 5, 6}};
static unsigned char gu[7] = {1, 2, 3, 4, 5, 6, 250};
long long gl[3] = {-1, -2, -3};
double gd[3] = {0.5, 1.5, 2.5};
static const int gk[4] = {7, 8, 9, 10};
int cube[2][3][4];
static struct rec gr[3] = {{1, 2}, {3, 4}, {5, 6}};
five ga = {5, 6, 7, 8, 9};
static struct holder gh = {1, {20, 21, 22, 23, 24}, {{1, 2, 3}, {4, 5, 6}}, {{1, 2}}, "xyz", {0}};

/* the constants of the unit */
static const int unit_sizes[] = {
    (int)sizeof(1 ? gi : gi), (int)sizeof(0 ? gs : gs), (int)sizeof(gi), (int)sizeof((gs)), (int)sizeof(("abcd")),
};
char unit_array[sizeof(1 ? gi : ga)];

#define KIND(e) _Generic((e), int *: 1, short *: 2, short (*)[3]: 3, unsigned char *: 4, long long *: 5, double *: 6, \
    struct rec *: 7, const int *: 8, char *: 9, short (*)[4]: 10, int **: 11, default: 0)
#define SIX(e) (int)sizeof(e), (int)sizeof *(e), (int)sizeof(((void)0, (e) + 1)), (int)sizeof((e)[0]), (int)sizeof(&(e)[1]), KIND(e)
#define ROW(name, e) printf("%s %d %d %d %d %d %d\n", name, SIX(e))
#define FORMS(name, a, p) do { \
    ROW(name " whole", (a)); \
    ROW(name " arms", c ? a : a); \
    ROW(name " constant", 0 ? a : a); \
    ROW(name " array pointer", c ? a : p); \
    ROW(name " pointer array", c ? p : a); \
    ROW(name " null", c ? a : (void *)0); \
    ROW(name " zero", !c ? 0 : a); \
    ROW(name " group", ((c ? (a) : (a)))); \
    ROW(name " nested", c ? !c ? a : p : ((void)0, a)); \
    ROW(name " comma", ((void)0, ((void)0, a))); \
    ROW(name " comma arms", ((void)0, c ? a : a)); \
    ROW(name " assigned", ((void)0, p = a)); \
    ROW(name " selected arms", _Generic(c, int: (c ? a : a))); \
} while (0)

static void objects(int c) {
    int li[4] = {1, 2, 3, 4};
    short ls[2][3] = {{1, 2, 3}, {4, 5, 6}};
    long long ll[2] = {1, 2};
    struct holder lh = gh, *ph = &lh;
    static double sd[5];
    int *pi = li;
    short (*ps)[3] = ls;
    short *pr = ls[0];
    long long *pl = ll;
    double *pd = sd;
    unsigned char *pu = gu;
    struct rec *pc = gr;
    char *pt = lh.s;
    const int *pk = gk;
    int **pp = lh.p;

    FORMS("global int", gi, pi);
    FORMS("global rows", gs, ps);
    FORMS("global row", gs[1], pr);
    FORMS("global byte", gu, pu);
    FORMS("global long long", gl, pl);
    FORMS("global double", gd, pd);
    FORMS("global const", gk, pk);
    FORMS("global record", gr, pc);
    FORMS("global typedef", ga, pi);
    FORMS("local int", li, pi);
    FORMS("local rows", ls, ps);
    FORMS("local row", *ls, pr);
    FORMS("local long long", ll, pl);
    FORMS("static double", sd, pd);
    FORMS("member int", lh.n, pi);
    FORMS("member rows", ph->t, ps);
    FORMS("member record", ph->r, pc);
    FORMS("member char", lh.s, pt);
    FORMS("member pointer", ph->p, pp);
    FORMS("string", "abcdef", pt);
    printf("%d %d\n", (int)sizeof(c ? cube : cube), (int)sizeof(c ? cube[0] : cube[1]));
    printf("%d %d\n", (int)sizeof *(c ? cube : cube), (int)sizeof *((void)0, cube[1]));
    printf("%d %d\n", KIND(({ gi; })), KIND(({ ls; })));
}

/* a parameter is a pointer already, a variable array is not */
static void others(int c, int param[5], int n) {
    int v[n];
    v[0] = c;
    printf("%d %d %d\n", (int)sizeof(c ? param : gi), (int)sizeof(c ? v : v), (int)sizeof((void)0, ((void)0, v)));
    printf("%d %d %d %d\n", KIND(param), KIND(c ? param : gi), (int)sizeof v, v[0]);
}

/* what must not decay */
static void kept(int c) {
    int li[4] = {1, 2, 3, 4};
    struct holder lh = gh, *ph = &lh;
    printf("%d %d %d\n", (int)sizeof(_Generic(c, int: gi)), (int)sizeof _Generic(c, char: 0, default: li), (int)sizeof(_Generic(c, int: (gs))));
    printf("%d %d %d\n", (int)sizeof(_Generic(c, int: ph->n)), (int)sizeof((_Generic(c, int: gr))), (int)sizeof(_Generic(c, int: _Generic(c, int: gu))));
    printf("%d %d %d %d\n", (int)sizeof("abcd"), (int)sizeof(("abcd")), (int)sizeof((("a" "bc"))), (int)sizeof("")) ;
    printf("%d %d %d\n", (int)sizeof(c ? "abcd" : "xyz"), (int)sizeof("abcd"[0]), (int)sizeof *"abcd");
    printf("%d %d\n", (int)sizeof((L"ab")) / (int)sizeof(L'a'), (int)sizeof(_Generic(c, int: "abcd")));
    printf("%d %d %d\n", (int)sizeof((c ? ph : &lh)->n), (int)sizeof(((void)0, ph)->t), (int)sizeof((c ? ph : &lh)->t[1]));
    printf("%d %d\n", (int)sizeof *&gi, (int)sizeof *(c ? &gi : &ga));
    printf("%d %d %d %d\n", (int)sizeof(&*gi), (int)sizeof &*gs, (int)sizeof(&(*gs)), KIND(&*gs));
}

/* typeof names the same type */
static int types(int c) {
    int li[4] = {1, 2, 3, 4};
    short ls[2][3] = {{1, 2, 3}, {4, 5, 6}};
    struct holder lh = gh, *ph = &lh;
    __typeof__((gi)) a = {1, 2, 3}, a2;
    __typeof__(li) b;
    __typeof__(((ls))) d = {{7, 8, 9}, {10, 11, 12}};
    __typeof__(ph->n) e;
    __typeof__((c ? ph : &lh)->t) f;
    __typeof__("abcd") g = {'a', 'b'};
    __typeof__(_Generic(c, int: gd)) h = {1.5};
    __typeof__(lh.p) i;
    __typeof__(gl[0]) j = 5;
    printf("%d %d %d %d\n", (int)sizeof a, (int)sizeof a2, (int)sizeof b, (int)sizeof d);
    printf("%d %d %d %d %d %d\n", (int)sizeof e, (int)sizeof f, (int)sizeof g, (int)sizeof h, (int)sizeof i, (int)sizeof j);
    a2[4] = 1; b[3] = 2; e[4] = 3; f[1][2] = 4; i[5] = li;
    printf("%d %d %d %d %d %d %s %g %d\n", a[2] + a[4], a2[4] + b[3], d[1][2], e[4], f[1][2], i[5][1], g, h[0] + h[2], (int)j);

    __typeof__(c ? gi : gi) p = li;
    __typeof__(((void)0, li)) q = gi, q2 = li;
    __typeof__(c ? ls : gs) r = ls, r2 = gs;
    __typeof__((p = li)) s = gi + 1;
    __typeof__(ls + 1) t = ls + 1;
    __typeof__(&*gs) u = gs;
    __typeof__(({ gi; })) w = li;
    __typeof__(c ? ({ gi; }) : li) w2 = li;
    printf("%d %d %d %d %d %d %d %d\n", (int)sizeof p, (int)sizeof q, (int)sizeof r, (int)sizeof s, (int)sizeof t, (int)sizeof *r, (int)sizeof *t, (int)(sizeof w + sizeof w2));
    printf("%d %d %d %d %d %d %d %d %d\n", p[1], q[1], q2[2], r[1][2], r2[1][0], s[1], t[0][1], u[1][1], w[3] + w2[0]);
    r2++;
    r[0][1] = 77;
    return r2[0][2] + ls[0][1] + (int)(r2 - gs);
}

#define PICK(e, ...) _Generic((e), __VA_ARGS__, default: 0)
#define SIZE(e) (int)sizeof(e)

/* the type of an assignment is the type of its left operand */
static void assigned(void) {
    const int *k = 0;
    const char *s = 0;
    long long *l = 0;
    int i = 0, *p = gi;
    long long big = 0;
    short sh = 0;
    printf("%d %d %d\n", KIND(k = gi), PICK(s = "x", char *: 1, const char *: 2), KIND(l = gl));
    printf("%d %d %d\n", PICK(big = i, int: 1, long: 2, long long: 3), PICK(sh = 7, short: 1, int: 2),
           PICK(sh += 7, short: 1, int: 2));
    printf("%d %d %d\n", PICK(i <<= 1, int: 1), PICK(big == i, int: 1), PICK(big <= i, int: 1));
    printf("%d %d %d\n", KIND(p += 1), KIND(*&p = gi), PICK(i >= big ? sh : big, long long: 1));
    printf("%d %d %d\n", SIZE(big = i), SIZE(sh = i), i + (int)big + sh + (k == gi) + (s != 0) + (p == gi) + (l == 0));
}

/* values are right too */
static void values(int c) {
    int li[4] = {1, 2, 3, 4}, *p;
    printf("%d %d %d %d\n", (c ? gi : li)[2], (!c ? gi : li)[2], ((void)0, gi)[3], *((c ? li : gi) + 3));
    printf("%d %d %d\n", (c ? gs : gs)[1][2], (int)((char *)((c ? gs : gs) + 1) - (char *)gs), ((void)0, gs)[1][0]);
    printf("%d %d %s\n", (p = li)[1], (c ? gr : gr)[2].a, c ? "yes" : "no");
    printf("%d %d\n", (int)((char *)&(c ? gs : gs)[1] - (char *)gs), (int)((char *)(&gi + 1) - (char *)gi));
    enum { SMALL = sizeof(1 ? gi : gi), LARGE = sizeof((gi)) };
    char room[sizeof(1 ? gs : gs)];
    static int kept_size = sizeof(0 ? gl : gl);
    printf("%d %d %d %d\n", SMALL, LARGE, (int)sizeof room, kept_size);
}

static int twice(int x) { return 2 * x; }
int later(int); /* never defined */
#define CALL(e) _Generic((e), int (*)(int): 1, int *: 2, default: 0)

/* a function decays too */
static void functions(int c) {
    printf("%d %d %d %d\n", (int)sizeof(c ? twice : twice), (int)sizeof((void)0, twice), (int)sizeof(&twice), (int)sizeof &*twice);
    printf("%d %d %d\n", CALL(later), CALL(*later), CALL(**later));
    printf("%d %d %d %d\n", CALL(twice), CALL(*twice), CALL(**twice), CALL(c ? c ? twice : *twice : twice));
    printf("%d %d %d\n", CALL(((void)0, twice)), CALL(c ? twice : 0), CALL(*&gi[1]));
    printf("%d %d %d\n", (c ? twice : twice)(4), ((void)0, twice)(5), (*(c ? twice : 0))(6));
}

int main(int argc, char **argv) {
    (void)argv;
    for (int i = 0; i < 5; i++) printf("%d ", unit_sizes[i]);
    printf("%d\n", (int)sizeof unit_array);
    objects(argc);
    others(argc, gi, 6);
    kept(argc);
    printf("%d\n", types(argc));
    assigned();
    values(argc);
    functions(argc);
    return 0;
}
