/* A later initializer for the same object. A value, a string or a braced list replaces the whole
 * object; without braces only the members it reaches change. */
#include <stdio.h>

static int gi[4] = {10, 20, 30, 40};
static int inc(int x) { return x + 1; }

typedef int (*Fn)(int);
struct I { int a, b; };
struct N { struct I i; const char *s; };
struct O { struct I m; int *p; Fn f; int r[3]; char t[6]; struct I v[2]; struct N n; int s; };

static int dirty(void) {
    volatile unsigned char b[1024];
    for (int i = 0; i < 1024; i++) b[i] = 0xa5;
    return b[7];
}

static void show(const struct O *o) {
    printf("%d %d %d %d", o->m.a, o->m.b, o->p ? *o->p : -1, o->f ? o->f(4) : -1);
    printf(" %d %d %d", o->r[0], o->r[1], o->r[2]);
    for (int i = 0; i < 6; i++) printf(" %d", o->t[i]);
    printf(" %d %d %d %d", o->v[0].a, o->v[0].b, o->v[1].a, o->v[1].b);
    printf(" %d %d %s %d\n", o->n.i.a, o->n.i.b, o->n.s ? o->n.s : "-", o->s);
}

#define FULL .m = {1, 2}, .p = gi + 1, .f = inc, .r = {4, 5, 6}, .t = "abcde", \
             .v = {{7, 8}, {9, 10}}, .n = {{11, 12}, "xy"}, .s = 13
#define BRACED {FULL, .m = {.a = 70}, .p = 0, .f = 0, .r = {[1] = 50}, .t = "z", .v = {[1] = {.b = 3}}, .n = {.i = {5}}}
#define ELIDED {FULL, .m = 70, .r = 40, .v = 71, .n = 72}
#define INNER {FULL, .m.b = 20, .r[2] = 60, .v[0] = {5}, .v[1].a = 90, .n.s = 0}
#define AGAIN {FULL, .m = {3, 4}, 0, 0, {8}, {'q'}, {{6}}, {{2}}}

static struct O f0 = BRACED, f1 = ELIDED, f2 = INNER, f3 = AGAIN;

/* The second element is reached again without a designator. */
#define ROWS {[1] = {{5, 6}, "p"}, [0] = {{1, 2}, "q"}, {{4}}}
#define ROWS_ELIDED {[1] = {{5, 6}, "p"}, [0] = {{1, 2}, "q"}, 4}

static struct N fr[2] = ROWS, fe[2] = ROWS_ELIDED;

static void rows(const struct N *n) {
    for (int i = 0; i < 2; i++) printf("%d %d %s ", n[i].i.a, n[i].i.b, n[i].s ? n[i].s : "-");
    printf("\n");
}

static void in_static(void) {
    static struct O a = BRACED, b = ELIDED, c = INNER, d = AGAIN;
    static struct N r[2] = ROWS, e[2] = ROWS_ELIDED;
    show(&a); show(&b); show(&c); show(&d); rows(r); rows(e);
}

static void in_auto(void) {
    struct O a = BRACED, b = ELIDED, c = INNER, d = AGAIN;
    struct N r[2] = ROWS, e[2] = ROWS_ELIDED;
    show(&a); show(&b); show(&c); show(&d); rows(r); rows(e);
}

int main(void) {
    show(&f0); show(&f1); show(&f2); show(&f3); rows(fr); rows(fe);
    in_static();
    if (dirty()) in_auto();
    return 0;
}
