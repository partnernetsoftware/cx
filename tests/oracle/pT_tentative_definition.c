/* C99 6.9.2: file-scope objects declared without an initializer, used, and
 * defined later. One object with one address holds the initial value. */
#include <stdio.h>

typedef struct { char *p; long n; } s_t;
typedef int (*fn_t)(int);
typedef int row_t[3];
struct op { const char *n; int (*f)(int); int k; };
union word { int i; char c[6]; };

static int ints[3];
static int *whole = ints;
#ifdef __aarch64__ /* the default compiler takes no offset in a static address there */
static int *mid, *end;
#else
static int *mid = &ints[1], *end = ints + 3;
#endif
static int next_object[2];
int plain[2], grid[2][2];
static char text[4];
static double reals[2];
static float singles[2];
static s_t rec, recs[2];
static union word word;
static row_t row;
static fn_t call, calls[2];
static const struct op table[2], single;
static int number;
static char *string;
static double real;
static int thrice[3];

/* An array of unknown size gets its extent from the later declaration. */
int open_init[], open_plain[];
s_t open_recs[];
int guard[4];

/* extern first, then tentative, then defined. */
extern int thrown[2];
static int from_extern(void) { return thrown[1]; }
int thrown[2];
static int from_tentative(void) { return thrown[1]; }
int thrown[2] = { 7, 8 };

static int *addr1(void) { return ints; }
static int *third1(void) { return thrice; }
static int thrice[3];
static int *third2(void) { return thrice; }
static void early(void) {
    printf("%d %d %d %c %g %g\n", ints[1], plain[1], grid[1][0], text[1], reals[1], singles[1]);
    printf("%ld %s %ld %d %d\n", rec.n, recs[1].p, recs[1].n, word.i, row[2]);
    printf("%d %d %d %s %d\n", call(1), calls[1](1), table[1].f(5) + table[0].k, table[1].n, single.f(single.k));
    printf("%d %s %g %d %d %ld\n", number, string, real, open_init[2], open_plain[4], open_recs[2].n);
}
static void change(int i) { ints[i] += 10; recs[i].n += 10; thrice[i] += 10; }

static int inc(int v) { return v + 1; }
static int twice(int v) { return v * 2; }

static int ints[3] = { 4, 5, 6 };
static int next_object[2] = { 7, 8 };
int plain[2] = { 1, 2 }, grid[2][2] = { { 1, 2 }, { 3, 4 } };
static char text[4] = "abc";
static double reals[2] = { 1, 2.5 };
static float singles[2] = { 1, 3.5f };
static s_t rec = { "r", 3 }, recs[2] = { { "a", 1 }, { "b", 2 } };
static union word word = { 9 };
static row_t row = { 1, 2, 3 };
static fn_t call = inc, calls[2] = { 0, twice };
static const struct op table[2] = { { "inc", inc, 1 }, { "twice", twice, 2 } }, single = { "one", inc, 40 };
static int number = 5;
static char *string = "str";
static double real = 1.25;
static int thrice[3] = { 1, 2, 3 };
int open_init[3] = { 1, 2, 3 }, open_plain[5];
s_t open_recs[] = { { 0, 1 }, { 0, 2 }, { 0, 3 } };

static int *addr2(void) { return ints; }
static int *third3(void) { return thrice; }

/* A declaration without an initializer after the definition changes nothing. */
static int ints[3];
static s_t rec;
static int thrice[3];
static fn_t call;

int main(void) {
    open_plain[4] = 7;
#ifdef __aarch64__
    mid = &ints[1]; end = ints + 3;
#endif
    early();
    change(1);
    printf("%d %d %d\n", from_extern(), from_tentative(), thrown[1]);
    printf("%d %d %d %d\n", addr1() == addr2(), addr1() == ints, addr1()[1], *mid);
    printf("%d %d %d\n", third1() == third2() && third2() == third3() && third3() == thrice, third1()[1], thrice[2]);
    printf("%d %d %d %d\n", whole == ints, (int)(end - ints), end[-1], next_object[0]);
    printf("%ld %ld %d %d\n", rec.n, recs[1].n, call(6), guard[0] + guard[1] + guard[2]);
    printf("%d %d %d %d\n", (int)sizeof open_init, (int)sizeof open_plain, (int)sizeof open_recs, (int)sizeof ints);
    { static int ints[2] = { 8, 9 }; extern int plain[2]; printf("%d %d\n", ints[1], plain[0]); }
    return 0;
}
