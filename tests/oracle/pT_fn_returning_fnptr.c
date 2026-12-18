#include <stdio.h>

/* Functions that return function pointers, declared and defined with the
   nested declarator, and struct members that point to such functions. */
static int hits;
static void hello(void) { hits += 1; }
static void world(void) { hits += 10; }

static void (*pick(int which))(void);
static void (*pick(int which))(void) { return which ? world : hello; }
static int (*adder(void *p, const char *n))(int, int);
static int add(int a, int b) { return a + b; }
static int (*adder(void *p, const char *n))(int, int) { (void)p; return n[0] == '+' ? add : 0; }

struct V {
    int v;
    void (*(*xDlSym)(void *, const char *))(void);
    int (*(*xOp)(void *, const char *))(int, int);
    int w;
};
static void (*sym(void *p, const char *n))(void) { (void)p; return n[0] == 'w' ? world : hello; }

int main(void) {
    struct V v = {1, sym, adder, 2};
    pick(0)();
    pick(1)();
    v.xDlSym(0, "w")();
    void (*f)(void) = v.xDlSym(0, "h");
    f();
    int (*op)(int, int) = v.xOp(0, "+");
    printf("%d %d %d %d %d\n", hits, op(3, 4), v.xOp(0, "-") == 0, v.v, v.w);
    return 0;
}
