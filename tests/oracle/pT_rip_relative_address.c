#include <stdio.h>

/* Addresses the Tape lowerer takes RIP-relative: a static object, a bss object,
   a function used as a value, and a global record of function pointers.
   Win64 PE (no base relocation for rel32) must resolve each like ELF does. */
static int x = 3;
static int zero_init[8];
static int *px = &x;
static int *pz = zero_init;
static void hello(void) { puts("hello"); }
static void (*fp)(void) = hello;
typedef void (*LF)(void *, int, const char *);
struct Cfg { LF log; void *arg; } cfg;
static void lg(void *a, int c, const char *m) { printf("log %d %s %d\n", c, m, a == 0); }

int main(void) {
    int *q = &x;
    void (*f)(void) = hello;
    zero_init[5] = 9;
    cfg.log = lg;
    cfg.log(cfg.arg, 7, "x");
    fp();
    f();
    printf("%d %d %d %d %d\n", *px, *q, pz[5], fp == hello, px == q);
    return 0;
}
