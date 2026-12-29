#include <stdio.h>

static const signed char small[] = {-1, -128, 127};
static const unsigned short half[] = {0x8123, 65535};
static const int row[2][3] = {{7, -23}, {[2] = 1234567}};
static const unsigned long long large[] = {0xfedcba9876543210ULL, 1};
static const float fractions[] = {-1.25f, 0.125f};
static const int *const refs[] = {&row[0][1], &row[1][2]};
static int writable[] = {3, 5};

int main(void) {
    static const double d[] = {0.125, -2.5, 1.0 + 0x1p-52};
    writable[0] += writable[1];
    printf("%d %u %d %d %d %d %d %d %d %d\n", small[1], (unsigned)half[0],
           *refs[0], *refs[1], row[0][2], row[1][0], large[0] == 0xfedcba9876543210ULL,
           (int)(fractions[0] * 8 + fractions[1] * 8), d[2] > 1.0, writable[0]);
    return d[0] * 8 != 1 || d[1] != -2.5 || ((unsigned long)d & 7) != 0;
}
