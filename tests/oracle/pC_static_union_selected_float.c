#include <stdio.h>

union Sample { unsigned char byte; float small; double wide; };
static union Sample file = { .wide = 0x1.9p+2 };

static float step(int delta) {
    static union Sample state = { .small = -0x1.2p+2f };
    state.small += delta;
    return state.small;
}

static double positive(void) {
    static union Sample state = { .wide = 0x1.6p+1 };
    return state.wide;
}

int main(void) {
    union Sample local = { .small = 0x1.4p-1f };
    int a = (int)(4 * step(0));
    int b = (int)(4 * step(2));
    int c = (int)(4 * step(0));
    printf("%d %d %d %d %d %d\n", a, b, c, (int)(8 * positive()),
           (int)(4 * file.wide), (int)(8 * local.small));
    return 0;
}
