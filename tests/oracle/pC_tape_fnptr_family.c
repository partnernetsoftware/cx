#include <stdio.h>

typedef int (*Binary)(int, int);
typedef struct { Binary run; } Ops;

static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }
static Binary selection = &add;
static Binary choose(int flag) { return flag ? add : sub; }
static int invoke(int (*cb)(int, int), int a, int b) { return (*cb)(a, b); }
static int next(int *counter) { *counter = *counter + 1; return *counter; }
static double weight(double x, int y, int z) { return x + y * z; }

int main(void) {
    Binary ary[2] = {add, sub};
    Ops ops = {add};
    Ops *p = &ops;
    int calls = 0;
    printf("%d %d %d %d %d %d %d\n", selection(2, 9), invoke(ary[1], 8, 3),
           p->run(next(&calls), 6), choose(0)(9, 2), ary[0](3, 7),
           (choose(1))(6, 7), (int)weight(1.5, 2, 3));
    printf("%d\n", calls);
    return 0;
}
