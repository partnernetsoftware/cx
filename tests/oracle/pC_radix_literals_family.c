#include <stdio.h>

static int g_oct = 0755;
static int g_hex = 0x10;

static int pick_oct(int v) {
    switch (v) {
    case 0: return 100;
    case 07: return 107;
    case 010: return 108;
    case 077: return 163;
    case 0x10: return 116;
    default: return -1;
    }
}

int main(void) {
    int a = 0;
    int b = 00;
    int c = 07;
    int d = 010;
    int e = 077;
    int f = 0755;
    int h1 = 0x10;
    int h2 = 0Xff;
    int dec = 10;
    printf("%d %d %d %d %d %d %d %d %d %d %d\n",
           a, b, c, d, e, f, h1, h2, dec, g_oct, g_hex);
    printf("%d %d %d %d %d %d\n",
           pick_oct(00), pick_oct(7), pick_oct(8), pick_oct(63), pick_oct(16), pick_oct(10));
    return 0;
}
