/* C99 6.5.15p6: a null pointer constant in one arm of a conditional takes the type of the other arm. */
int printf(const char *, ...);
#define NIL ((void *)0)
enum { ZERO, TWO = 2, LAST = TWO - 2 };
struct pair { int a; long long b; };
struct holder { double *member; int *list[2]; };

static int one = 1, zero, values[4] = {300, 70000, -5, 1234567};
static signed char bytes[3] = {-7, 100, 3};
static unsigned short shorts[3] = {65000, 1000, 9};
static unsigned units[2] = {4000000000u, 7};
static long long longs[2] = {1LL << 40 | 5, -9};
static float floats[2] = {1.5f, -2.25f};
static double doubles[2] = {2.5, -1e30};
static struct pair pairs[2] = {{1, 1LL << 33}, {3, 4}};
static int *table[2] = {values, values + 1};
int *file_pointer = values;

#define READ(p) *(one ? (p) : (void *)0), (one ? (p) : NIL)[1], *(zero ? (void *)ZERO : (p)), *((one ? (p) : (void *)(1 - 1)) + 1)
#define SIZES(p) (int)sizeof *(one ? (p) : (void *)0), (int)sizeof((one ? (p) : NIL)[0]), (int)sizeof *(one ? NIL : (p))

static void reads(void) {
    int *local = values;
    static int *kept = values;
    struct holder h = {doubles, {values + 2, values + 3}};
    struct holder *ph = &h;
    const int *constant = values;
    volatile long long *hot = longs;
    printf("%d %d %d %d\n", READ(local));
    printf("%d %d %d %d\n", READ(kept));
    printf("%d %d %d %d\n", READ(file_pointer));
    printf("%d %d %d %d\n", READ(values));
    printf("%d %d %d %d\n", READ(constant));
    printf("%d %d %d %d\n", READ(bytes));
    printf("%d %d %d %d\n", READ(shorts));
    printf("%u %u %u %u\n", READ(units));
    printf("%lld %lld %lld %lld\n", READ(longs));
    printf("%lld %lld %lld %lld\n", READ(hot));
    printf("%.2f %.2f %.2f %.2f\n", READ(floats));
    printf("%g %g %g %g\n", READ(doubles));
    printf("%g %g %g %g\n", READ(h.member));
    printf("%g %g %g %g\n", READ(ph->member));
    printf("%d %d\n", *(one ? h.list[0] : NIL), (one ? ph->list[1] : (void *)LAST)[-1]);
    printf("%d %d\n", **(one ? table : (void *)0), (one ? table : NIL)[1][0]);
    printf("%d %d %d\n", SIZES(local));
    printf("%d %d %d\n", SIZES(bytes));
    printf("%d %d %d\n", SIZES(shorts));
    printf("%d %d %d\n", SIZES(longs));
    printf("%d %d %d\n", SIZES(floats));
    printf("%d %d %d\n", SIZES(doubles));
    printf("%d %d %d\n", (int)(sizeof *(one ? pairs : NIL) == sizeof(struct pair)),
           (int)(sizeof(one ? pairs : NIL)->b), (int)(sizeof *(one ? table : NIL) == sizeof(int *)));
}

static void writes(void) {
    int i[3] = {1, 2, 3}, *p = i;
    long long l[2] = {1, 2}, *lp = l;
    short s[2] = {1, 2}, *sp = s;
    double d[2] = {1, 2}, *dp = d;
    struct pair r[2] = {{1, 2}, {3, 4}}, *rp = r;
    int *pointers[2] = {i, i + 1}, **pp = pointers;
    *(one ? p : (void *)0) = 70000;
    *((one ? p : NIL) + 1) = -70000;
    *(zero ? NIL : p + 2) += 1000;
    printf("%d %d %d\n", i[0], i[1], i[2]);
    printf("%d %d", (*(one ? p : (void *)0))++, ++*(one ? p + 1 : (void *)ZERO));
    printf(" %d %d\n", i[0], i[1]);
    *(one ? lp : NIL) = 1LL << 45;
    *((one ? lp : NIL) + 1) -= 1LL << 40;
    printf("%lld %lld\n", l[0], l[1]);
    *(one ? sp : NIL) = 30000;
    *((one ? sp : NIL) + 1) <<= 9;
    printf("%d %d\n", s[0], s[1]);
    *(one ? dp : NIL) = 0.125;
    *((one ? dp : NIL) + 1) *= 1.5;
    printf("%g %g\n", d[0], d[1]);
    (*(one ? rp : (void *)0)).b = 1LL << 50;
    (*(one ? rp + 1 : NIL)).a = 80000;
    *(one ? rp + 1 : NIL) = *(one ? rp : (void *)LAST);
    (*(one ? rp : NIL)).a = 90000;
    (one ? rp : NIL)->b++;
    printf("%d %lld %d %lld\n", r[0].a, r[0].b, r[1].a, r[1].b);
    *(one ? pp : NIL) = i + 2;
    printf("%d %d\n", *pointers[0], **(one ? pp + 1 : (void *)0));
}

static void nested(void) {
    int *p = values, *q = values + 1;
    printf("%d %d %d\n", *(zero ? zero ? q : NIL : p), *(zero ? NIL : zero ? q : one ? p : NIL),
           (one ? one ? q : NIL : (void *)0)[2]);
}

#define KIND(e, type) _Generic(e, type: 1, void *: 2, default: 3)
#define KINDS(p, type) KIND(one ? (p) : (void *)0, type), KIND(one ? NIL : (p), type), KIND(one ? (p) : ZERO, type), \
    KIND(one ? (p) : (void *)ZERO, type), KIND(one ? (void *)(LAST) : (p), type), KIND(one ? (p) : (void *)(1 - 1), type), \
    KIND(one ? (p) : (void *)'\0', type), KIND(one ? (p) : !1, type), KIND(one ? (p) : (void *)(char)0, type)
/* These give void *: no constant, not zero, or a pointer that is no constant. */
#define VOIDS(p, type) KIND(one ? (p) : (void *)(long long)zero, type), KIND(one ? (void *)TWO : (p), type), KIND(one ? (p) : any, type), \
    KIND(one ? any : (p), type), KIND(one ? (p) : (0, (void *)0), type)

static void types(void) {
    int *p = values, **pp = table;
    const int *constant = values;
    const char *text = "x";
    struct pair *record = pairs;
    long long *wide = longs;
    void *any = values;
    int (*row)[4] = &values;
    printf("%d%d%d%d%d%d%d%d%d\n", KINDS(p, int *));
    printf("%d%d%d%d%d%d%d%d%d\n", KINDS(pp, int **));
    printf("%d%d%d%d%d%d%d%d%d\n", KINDS(constant, const int *));
    printf("%d%d%d%d%d%d%d%d%d\n", KINDS(text, const char *));
    printf("%d%d%d%d%d%d%d%d%d\n", KINDS(record, struct pair *));
    printf("%d%d%d%d%d%d%d%d%d\n", KINDS(wide, long long *));
    printf("%d%d%d%d%d\n", VOIDS(p, int *));
    printf("%d%d%d%d%d\n", VOIDS(pp, int **));
    printf("%d%d%d%d%d\n", VOIDS(record, struct pair *));
    printf("%d %d\n", (one ? row : NIL)[0][1], (int)sizeof *(one ? row : NIL));
    printf("%d %d\n", _Generic(one ? constant : any, const void *: 1, void *: 2, default: 3),
           _Generic(one ? any : text, const void *: 1, void *: 2, default: 3));
    printf("%d %d\n", _Generic(one ? p : (const void *)0, const void *: 1, void *: 2, default: 3),
           _Generic(one ? text : (int)0, const char *: 1, char *: 2, default: 3));
    {
        int ZERO = 4; /* no enumerator here */
        printf("%d %d\n", KIND(one ? p : (void *)(long long)ZERO, int *), KIND(zero ? (void *)(long long)ZERO : p, int *));
    }
}

static void compares(void) {
    int *p = values;
    printf("%d%d%d%d\n", (one ? p : (void *)0) == p, (zero ? p : (void *)ZERO) == p, (zero ? p : (void *)0) == NIL,
           (one ? NIL : p) != (void *)ZERO);
    int *a = one ? p : (void *)ZERO, *b = zero ? p : ZERO, *c;
    c = one ? (void *)LAST : p;
    printf("%d %d %d\n", *a, b == NIL, c == ZERO);
}

int main(void) {
    reads();
    writes();
    nested();
    types();
    compares();
    return 0;
}
