// covers: C99-6.5.2.5 C99-6.8
#include <stdio.h>

static int calls;
static int selector(int x) { ++calls; return x; }

static int dispatch(int n) {
    switch ((int){ selector(n) }) {
    case -4: return 10;
    case 7: return 20;
    default: return 30;
    }
}

int main(void) {
    int a = dispatch(-4), b = dispatch(7), c = dispatch(1);
    printf("%d %d %d %d\n", a, b, c, calls);
    return 0;
}
