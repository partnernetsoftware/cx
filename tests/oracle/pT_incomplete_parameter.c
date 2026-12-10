#include <stdio.h>

struct Forward *item;
struct Forward const *view;
static int get(struct Forward const *p);
struct Forward { int value; };

static int get(struct Forward const *p) { return p->value; }
static int plus(int n) { return n + 10; }
static int diff(int n) { return 7 - n; }

typedef int (*Callbacks[2])(int);
static int choose(int (*[2])(int), int);
static int choose(Callbacks funcs, int idx) { return (*funcs[idx])(5); }
static int invoke(int (int), int);
static int invoke(int fn(int), int value) { return fn(value); }

int main(void) {
    struct Forward obj = {42};
    item = &obj;
    view = item;
    int (*callbacks[2])(int);
    callbacks[0] = plus;
    callbacks[1] = diff;
    printf("%d %d %d %d %d\n", get(view), item->value,
           choose(callbacks, 0), choose(callbacks, 1), invoke(plus, 9));
    return 0;
}
