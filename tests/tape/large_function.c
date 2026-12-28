/* A function of more than one MiB of code, with a jump over nearly all of it, and calls and returns in its last part. */
#include <stdio.h>

#define R4(x) x x x x
#define R64(x) R4(R4(R4(x)))
#define STEP a = a * 5 + b; b ^= a >> 3; if (a & 1) c += b;

static int leaf(int x) { return x + 1; }
static unsigned large(int n) {
    unsigned a = (unsigned)n, b = 7, c = 0;
    int v[4] = {1, 2, 3, 4};
    if (n > 0) {
        R64(R64(STEP))
        R64(R64(STEP))
        for (int i = 0; i < n; i++) c += (unsigned)v[i];
    }
    return a + b * 3 + c + (unsigned)leaf(n) + (n > 1 ? large(n - 2) : 0);
}
int main(void) {
    printf("%u %u %u\n", large(0), large(1), large(4));
    return 0;
}
