// covers: C99-6.5.2.2 6.7.5.2
#include <stdio.h>

typedef int (*Op)(int);
static int add(int x) { return x + 3; }
static int mul(int x) { return x * 2; }
static Op global[] = { [2] = add, [0] = mul };

static int consume(Op ops[], int i) { return ops[i](7); }

int main(void) {
    static Op saved[3] = {mul, add};
    Op local[] = {add, mul, add};
    int (*direct[2])(int) = {mul, add};
    int i = 0;
    int a = local[i++](5);
    local[i] = direct[1];
    global[1] = local[1];
    saved[2] = global[0];
    int b = (*global[1])(19);
    int c = consume(saved, 2);
    int d = direct[0](9);
    printf("%d %d %d %d %d\n", a, b, c, d, i);
    printf("%d %d %d\n", (int)(sizeof global / sizeof *global), saved[0] == saved[2],
           local[0] == global[2]);
    return 0;
}
