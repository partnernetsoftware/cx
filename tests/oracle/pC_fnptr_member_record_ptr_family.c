#include <stdio.h>

/* Regression family for function pointers taking record pointers / by-value records:
 * sources (struct member ., pointer member ->, typedef, array, global)
 * x arguments (&local struct, struct pointer variable, NULL, by-value struct). */
typedef struct { int c; double w; } Rep;
struct Box { long tag; int v; };

typedef int (*SetFn)(int, Rep *);
typedef int (*MixFn)(Rep, Rep *, struct Box *);

typedef struct {
    int (*set_rep)(int, Rep *);
    double (*read_const)(const Rep *, double);
    int (*set_ptr)(Rep **, Rep *);
    long (*sum_arr)(int, Rep arr[], struct Box *);
    MixFn mix;
} Table;

static int fn_set_rep(int a, Rep *r) {
    if (!r) return -a;
    r->c = a;
    r->w = a * 0.5;
    return a + 1;
}
static double fn_read_const(const Rep *r, double scale) {
    return r ? (r->c * scale + r->w) : -1.0;
}
static int fn_set_ptr(Rep **dst, Rep *src) {
    *dst = src;
    return src ? src->c : -9;
}
static long fn_sum_arr(int n, Rep arr[], struct Box *b) {
    long s = b ? (b->tag + b->v) : 0;
    for (int i = 0; i < n; i++) s += arr[i].c;
    return s;
}
static int fn_mix(Rep val, Rep *out, struct Box *b) {
    int base = val.c + (b ? b->v : 0);
    if (out) { out->c = base; out->w = val.w + 1.0; }
    return base;
}

static Rep g_rep = { 10, 5.0 };
static struct Box g_box = { 100, 7 };
static Table g_tbl = { fn_set_rep, fn_read_const, fn_set_ptr, fn_sum_arr, fn_mix };
static SetFn g_set = fn_set_rep;

int main(void) {
    Rep loc = { 0, 0.0 };
    Rep *ploc = &loc;
    Rep arr[2] = { { 3, 1.5 }, { 4, 2.0 } };
    Rep *slot = 0;
    Table *pt = &g_tbl;
    SetFn arr_fn[2] = { fn_set_rep, fn_set_rep };

    int r1 = g_tbl.set_rep(5, &loc);          /* member + &local */
    int r2 = pt->set_rep(9, &g_rep);          /* -> member + &global */
    int r3 = g_set(6, ploc);                  /* global typedef + ptr var */
    int r4 = arr_fn[1](4, (Rep *)0);          /* array + NULL */
    double r5 = pt->read_const(ploc, 2.0) + g_tbl.read_const(&arr[1], 1.5);
    int r6 = g_tbl.set_ptr(&slot, ploc);
    long r7 = pt->sum_arr(2, arr, &g_box);
    int r8 = g_tbl.mix(arr[0], &loc, &g_box); /* member + by-value + &local + &global */
    int r9 = pt->mix(arr[1], (Rep *)0, (struct Box *)0);
    printf("%d %d %d %d %.1f | %d %d | %ld | %d %d %.1f %d\n",
           r1, r2, r3, r4, r5, r6, slot->c, r7, r8, loc.c, loc.w, r9);
    return 0;
}
