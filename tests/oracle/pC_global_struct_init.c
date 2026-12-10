/* Global struct brace-init regression (v0.5.98 P0):
 * verifies all fields (including narrow/4-byte fields after field 0) are initialized. */
#include <stdio.h>

struct P { int x; int y; };
struct P gp = {11, 22};
static const struct P gcp = {33, 44};

typedef struct { int x; int y; } Pt;
Pt gtp = {8, 9};

struct Mixed { char a; short b; int c; long d; };
struct Mixed gm = {1, 20, 300, 4000L};

int main(void) {
    printf("%d %d\n", gp.x, gp.y);
    printf("%d\n", gcp.x + gcp.y);
    printf("%d\n", gtp.x + gtp.y);
    printf("%d %d %d %ld\n", (int)gm.a, (int)gm.b, gm.c, gm.d);
    return 0;
}
