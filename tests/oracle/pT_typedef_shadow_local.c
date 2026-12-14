#include <stdio.h>

typedef struct { int a; } step;
typedef int result;

static int count(void) {
    int step, bad = 0;
    int result = 4;
    step = 3;
    return step + bad + result;
}

int main(void) {
    step s;
    s.a = 10;
    result r = 5;
    printf("%d\n", count() + s.a + r);
    return 0;
}
