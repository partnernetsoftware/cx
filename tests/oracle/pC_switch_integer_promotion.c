#include <limits.h>
#include <stdint.h>
#include <stdio.h>

static int signed_byte(signed char x)
{
    switch (x) {
    case -3: return 11;
    case 'A': return 13;
    default: return 1;
    }
}

static int fixed_byte(int8_t x)
{
    switch (x + 256) {
    case 253: return 17;
    default: return 2;
    }
}

static int unsigned_byte(unsigned char x)
{
    switch (x - 256) {
    case -1: return 19;
    default: return 4;
    }
}

static int short_pair(short s, unsigned short u)
{
    int v = 0;
    switch (s) {
    case -123: v = 23; break;
    }
    switch (u - 65536) {
    case -1: v += 29; break;
    }
    return v;
}

static int wide(long x, unsigned long long y)
{
    int v = 0;
    switch (x) {
    case -32769L: v = 31; break;
    default: v = 5; break;
    }
    switch (y) {
    case 0x100000000ULL: v += 37; break;
    case 0: v += 7; break;
    }
    return v;
}

int main(void)
{
    signed char sc[] = {-3, 'A'};
    unsigned char uc = 255;
    int a = signed_byte(sc[0]), b = signed_byte(sc[1]);
    int c = fixed_byte(sc[0]), d = unsigned_byte(uc);
    int e = short_pair(-123, 65535);
    int f = wide(-32769L, 0x100000000ULL), g = wide(0L, 0ULL);
    printf("%d %d %d %d %d %d %d\n", a, b, c, d, e, f, g);
    return 0;
}
