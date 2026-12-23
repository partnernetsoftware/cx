/* Designated initializers for a function pointer array in a block. */
#include <stdio.h>

typedef int (*Op)(int);

static int inc(int x) { return x + 1; }
static int ten(int x) { return x * 10; }
static int neg(int x) { return -x; }
static double half(double x) { return x / 2; }

enum { OP_INC, OP_NEG = 2, OP_COUNT = 5 };

static int dirty(void) {
    volatile unsigned char b[512];
    for (int i = 0; i < 512; i++) b[i] = 0xa5;
    return b[7];
}

static void show(Op *v, int n) {
    for (int i = 0; i < n; i++) {
        if (v[i]) printf(" %d", v[i](i + 3));
        else printf(" -");
    }
    printf("\n");
}

static void one(void) { int (*v[1])(int) = {[0] = &ten}; show(v, 1); }
static void gap(void) { int (*v[4])(int) = {[2] = ten}; show(v, 4); }
static void next(void) { int (*v[4])(int) = {[1] = inc, neg}; show(v, 4); }
static void back(void) { int (*v[4])(int) = {[3] = inc, [0] = neg, ten}; show(v, 4); }
static void again(void) { int (*v[2])(int) = {inc, ten, [0] = neg}; show(v, 2); }
static void names(void) { int (*v[OP_COUNT])(int) = {[OP_INC] = inc, [OP_NEG] = neg,}; show(v, OP_COUNT); }
static void null(void) { int (*v[3])(int) = {inc, ten, neg, [1] = 0}; show(v, 3); }
static void plain(void) { int (*v[4])(int) = {inc, &ten}; show(v, 4); }
static void fixed(void) { static int (*v[4])(int) = {[1] = ten, [3] = inc}; show(v, 4); }

static void floating(void) {
    double (*v[3])(double) = {[1] = half};
    printf(" %d %.2f %d\n", v[0] == 0, v[1](5.0), v[2] == 0);
}

int main(void) {
    dirty(); one();
    dirty(); gap();
    dirty(); next();
    dirty(); back();
    dirty(); again();
    dirty(); names();
    dirty(); null();
    dirty(); plain();
    dirty(); fixed();
    dirty(); floating();
    return 0;
}
