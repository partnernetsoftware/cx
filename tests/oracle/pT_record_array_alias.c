/* Array typedefs whose element is a record, as in GMP's mpz_t. */
#include <stdio.h>
typedef struct { int alloc, size; unsigned long long *limb; } num_struct;
typedef num_struct num_t[1];
typedef num_struct *num_ptr;
typedef const num_struct *num_srcptr;
typedef struct { int n; long long tail; } trio[3];
struct Pt { char c; double x; };
typedef struct Pt pair[2];
typedef pair grid[2];
struct key { char head; num_t mod, exp; pair ends; int last; };
static num_t shared;
static trio table = { { 1, 10 }, { 2, 0 }, { 3, 30 } };
static void num_init(num_ptr p, unsigned long long *store) { p->alloc = 4; p->size = 0; p->limb = store; }
static void num_set(num_t r, unsigned long long v) { r->limb[0] = v; r->size = v != 0; }
static void num_add(num_t r, const num_t a, const num_t b) { r->limb[0] = a->limb[0] + b->limb[0]; r->size = 1; }
static unsigned long long num_get(num_srcptr p) { return p->size ? p->limb[0] : 0; }
static long long total(const trio t) {
    long long sum = 0;
    int i;
    for (i = 0; i < 3; i++) sum += t[i].n + t[i].tail;
    return sum;
}
int main(void) {
    unsigned long long s[5][4] = { { 0 } };
    num_t a, b, many[2];
    struct key k = { 0 };
    trio copy, *whole = &copy;
    static pair fixed = { [1] = { 'z', 2.5 } };
    grid g = { { { 'a', 1 }, { 'b', 2 } }, { { 'c', 3 } } };
    int i;
    num_init(a, s[0]); num_init(b, s[1]); num_init(k.mod, s[2]); num_init(many[1], s[3]); num_init(shared, s[4]);
    num_set(a, 40); num_set(b, 2);
    num_add(k.mod, a, b); num_add(many[1], k.mod, a); num_add(shared, shared, many[1]);
    printf("%llu %llu %llu %d\n", num_get(k.mod), num_get(many[1]), num_get(shared), a->size);
    for (i = 0; i < 3; i++) copy[i] = table[2 - i];
    printf("%lld %lld %d %d\n", total(table), total(copy), (*whole)[0].n, copy->n);
    printf("%d %d %d\n", (int)(sizeof(num_t) == sizeof(num_struct)), (int)(sizeof(trio) / sizeof table[0]),
           (int)((char *)(whole + 1) - (char *)whole == (int)sizeof copy));
    k.ends[1].x = 4.5; k.last = 9; k.exp->size = 6;
    printf("%.1f %.1f %d %d %d\n", k.ends[0].x, k.ends[1].x, k.last, k.exp->size, k.exp[0].alloc);
    printf("%c %.1f %d %c %c %.1f %d\n", fixed[1].c, fixed[1].x, fixed[0].c, g[0][1].c, g[1][0].c, g[1][0].x, g[1][1].c);
    return 0;
}
