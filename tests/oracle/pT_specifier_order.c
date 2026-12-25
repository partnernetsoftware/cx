/* C99 6.7p2: declaration specifiers in any order, for functions, objects, typedefs, parameters and members. */
#include <stdio.h>
#include <stdlib.h>

struct P { int x, y; };
struct Q { int x; } typedef Q;
int typedef Int;
long unsigned typedef int long U64;
const struct P typedef *PP;
struct Named { char c; } const typedef Named;
unsigned char typedef Byte, Row[3];
int typedef Fn(int), (*Fp)(int);
enum Colour { RED, GREEN = 5 } typedef Colour;

_Noreturn static void leave(int code) { printf("leave %d\n", code); exit(0); }
void static _Noreturn leave_too(void);
static inline _Noreturn void never(void) { leave(1); }
void extern _Noreturn also(void);

long static unsigned int long counter = 18446744073709551615ULL;
int const static limit = 7;
const static int limit2 = 8;
char const static *const words[] = { "a", "b" };
short const unsigned int static narrow = 65535;
char signed static negative = -5;
struct P static point = { 1, 2 };
struct P const static fixed = { 3, 4 };
const struct P extern shared;
struct P const shared = { 5, 6 };
int long extern long wide;
long long wide = -9;
struct Defined { int v; } static defined = { 11 };
struct { int v; } const static unnamed = { 12 };
double const static real = 2.5;
int _Alignas(16) static aligned = 13;
_Alignas(16) static struct P aligned_record = { 14, 15 };
struct P _Alignas(32) static aligned_tail = { 16, 17 };
Int const static from_typedef = 18;

int static add(int register a, int const b) { return a + b; }
int inline static twice(int a) { return 2 * a; }
struct P static make(int x) { struct P p = { x, x + 1 }; return p; }
struct P const static *pick(void) { return &fixed; }
char const *name(void);
const char *name(void) { return "name"; }
unsigned long static int long top(void) { return counter; }
double static inline half(double const d) { return d / 2; }
Fn static inc;
int static inc(int n) { return n + 1; }
struct M { int unsigned const a; char signed b; long const long int unsigned c; struct P const d; struct { int e; } const f; };

int static tick(void) {
    int static first = 10;
    unsigned long long const static *seen;
    const static short step = 3;
    seen = &counter;
    return (first += step) + (seen != 0);
}

static int sum(struct P const p, register struct P q, const Q r) { return p.x + p.y + q.x + q.y + r.x; }

int main(void) {
    int static calls = 40;
    const static int fixed_local = 41;
    int typedef Local;
    struct P typedef LocalP;
    struct In { int z; } typedef In;
    Local auto automatic = 42;
    int register fast = 43;
    struct P register rp = { 44, 45 };
    struct P static sp = { 46, 47 };
    LocalP lp = { 48, 49 };
    In in = { 50 };
    long unsigned int long big = 1ULL << 40;
    char unsigned byte = 200;
    int extern long long wide;
    int extern add(int, int);
    struct M m = { 1, -2, 3, { 4, 5 }, { 6 } };
    PP pp = &fixed;
    Named n = { 'n' };
    Row row = { 1, 2, 3 };
    Fp fp = inc;
    for (int const *w = &limit; w; w = 0) printf("%d %d\n", *w, limit2);
    printf("%llu %s%s %d %d\n", counter, words[0], words[1], narrow, negative);
    printf("%d %d %d %lld %d %d %.1f\n", point.y, fixed.x, shared.y, wide, defined.v, unnamed.v, real);
    printf("%d %d %d %d %d%d%d\n", aligned, aligned_record.y, aligned_tail.x, from_typedef,
           (int)((unsigned long long)&aligned % 16), (int)((unsigned long long)&aligned_record % 16),
           (int)((unsigned long long)&aligned_tail % 32));
    printf("%d %d %d %d %s %llu %.2f\n", add(1, 2), twice(4), make(8).y, pick()->y, name(), top(), half(5));
    printf("%d %d %d %d %d %d\n", (int)m.a, m.b, (int)m.c, m.d.y, m.f.e, (int)sizeof(struct M));
    printf("%d %d %d %d %d %d %d %d %d\n", ++calls, fixed_local, automatic, fast, rp.y, sp.x, lp.y, in.z, sp.y);
    printf("%llu %d %d %c %d %d %d\n", big, byte, pp->x, n.c, row[2], fp(6), (int)sizeof(U64));
    printf("%d %d %d\n", sum(point, sp, (Q){ 9 }), (int)sizeof(Byte), (int)(Colour)GREEN);
    tick();
    printf("%d\n", tick());
    if (calls == 41) leave_too();
    never();
}

_Noreturn void also(void) { leave(2); }
static void _Noreturn leave_too(void) { also(); }
