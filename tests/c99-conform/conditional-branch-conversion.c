// covers: C99-6.5.15 6.3.1.8
#include <stdio.h>
static unsigned select32(int p, int s, unsigned u) { return (p ? s : u) >> 31; }
static int count;
static int take(void) { count++; return -1; }
int main(void) {
    unsigned a = select32(1, -1, 2U), b = select32(0, -1, 2U);
    int c = (0 ? take() : 1U) == 1U;
    int d = (1 ? take() : 1U) == 0xffffffffU;
    printf("%u %u %d %d %d\n", a, b, c, d, count);
    return 0;
}
