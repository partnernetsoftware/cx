// covers: C99-6.3.1.2 C99-6.5.13 C99-6.5.14
#include <stdio.h>

static int calls;
static double get(double x) { calls = calls * 10 + 1; return x; }
static float rhs(float x) { calls = calls * 10 + 2; return x; }
int main(void) {
    int a = get(-0.0) && rhs(1.0f);
    int b = get(-1.5) || rhs(0.0f);
    int c = get(1.0) && rhs(-0.5f);
    int d = get(0.0) || rhs(-0.0f);
    printf("%d %d %d %d %d\n", a, b, c, d, calls);
    return 0;
}
