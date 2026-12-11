// covers: C99-6.5.2.2
#include <stdio.h>

typedef int (*Op)(int);
static int inc(int x) { return x + 2; }
static int dec(int x) { return x - 4; }

int main(void) {
    Op table[3] = { inc, dec, inc };
    int i = 0;
    int a = table[i++](11);
    table[i] = table[2];
    int b = (*table[i])(19);
    printf("%d %d %d %d\n", a, b, i, table[0] == table[1]);
    return 0;
}
