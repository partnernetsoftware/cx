// covers: C99-6.5.17 C99-6.5.15
#include <stdio.h>

static int seq;
static int digit(int value) { seq = 10 * seq + value; return value; }
static int select(int b) {
    return (digit(1), b ? (digit(2), digit(3)) : (digit(4), digit(5)));
}

int main(void) {
    int a = select(1);
    int s = seq;
    seq = 0;
    int b = select(0);
    printf("%d %d %d %d\n", a, s, b, seq);
    return 0;
}
