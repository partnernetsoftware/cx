// covers: C99-6.5.2.2
#include <stdio.h>
struct Pair { int a, b; };
static struct Pair change(int a, int b, int c, int d, int e,
                          int f, struct Pair pair, int tail) {
    pair.a += a + 2*b + 3*c + 4*d + 5*e + 6*f;
    pair.b -= tail;
    return pair;
}
int main(void) {
    struct Pair input = {9, 50};
    struct Pair output = change(1, 2, 3, 4, 5, 6, input, 23);
    printf("%d %d / %d %d\n", output.a, output.b, input.a, input.b);
    return 0;
}
