/* An enumeration tag of a block hides the outer one until the block ends (C99 6.2.1p4), and an
 * enumeration without a tag does not change the type of another one. */
#include <stdio.h>
enum plain { P0, P1 };
enum { UNTAGGED = -5 };
enum minus { M1 = -1, M0 };
typedef struct { enum plain a; enum minus b; } pair;

static int block(void) {
    int r;
    {
        enum plain { N = -4 };
        enum minus { U = 3 };
        enum plain a = -1;
        enum minus b = -1;
        r = (a < 0) * 10 + (b < 0);
        {
            enum minus { V = -9 };
            enum minus c = -1;
            r = r * 10 + (c < 0);
        }
        b = -1;
        r = r * 10 + (b < 0);
        for (int i = 0; i < 1; i++) {
            enum { W = -2 };
            enum plain { Q };
            enum plain d = -1;
            r = r * 10 + (d < 0) + (W + Q + 2);
        }
    }
    enum plain e = -1;
    enum minus f = -1;
    return (r * 10 + (e < 0)) * 10 + (f < 0);
}

int main(void) {
    enum plain x = -1;
    enum minus y = -1;
    printf("%d\n", block());
    printf("%d %d\n", x < 0, y < 0);
    printf("%lld %lld\n", (long long)x, (long long)y);
    printf("%d %d\n", (int)(x >> 31), (int)(y >> 31));
    pair p = {-1, -1};
    printf("%d %d\n", p.a < 0, p.b < 0);
    return 0;
}
