/* An enumeration tag hides the outer one, and each keeps its own type: unsigned int without a negative enumerator. */
#include <stdio.h>
enum plain { P0, P1 };
enum minus { M1 = -1, M0 };
typedef struct { enum plain a; enum minus b; } pair;
static int parameter(enum plain a, enum minus b) { return (a < 0) * 10 + (b < 0); }
static int inner(void) {
    enum plain { N = -4 } q = N;
    enum minus { U } u = -1;
    int r = (q < 0) * 10 + (u < 0);
    {
        enum minus { V = -9 } v = -1;
        enum plain w = -1;
        r = r * 100 + (v < 0) * 10 + (w < 0);
    }
    u = -1;
    return r * 10 + (u < 0);
}
int main(void) {
    enum plain x = -1;
    enum minus y = -1;
    pair p = {-1, -1};
    printf("%d %d\n", x < 0, y < 0);
    printf("%d\n", inner());
    x = -1; y = -1;
    printf("%d %d %d\n", x < 0, y < 0, parameter(-1, -1));
    printf("%d %d\n", p.a < 0, p.b < 0);
    return 0;
}
