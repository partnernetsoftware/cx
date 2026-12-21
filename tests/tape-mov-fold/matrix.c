/* Semantic matrix for the "mov r1 r0" fold (tools/check-tape-mov-fold.cx): every C binary operator over
 * locals, parameters and memory of each integer width, with a pending left operand (a + f(b)), so the
 * Tape front emits "load r0; mov r1 r0; ..." throughout.  The output must equal the C reference's. */
#include <stdio.h>
static long twice(long x) { return 2 * x; }
static int idf(int x) { return x; }
static long ops64(long a, long b, const long *p) {
    long r = 0;
    r += a + b; r += a - b; r += a * b; r ^= a / b; r += a % b; r += a & b; r += a | b; r ^= a ^ b;
    r += a << (b & 7); r += a >> (b & 7); r += a < b; r += a <= b; r += a > b; r += a >= b; r += a == b; r += a != b;
    r += p[0] + p[1]; r += p[1] - p[0]; r += a + twice(b); r += twice(a) - b; r += p[0] * twice(p[1]);
    return r;
}
static unsigned long opsu(unsigned long a, unsigned long b) {
    return (a / b) + (a % b) * 3 + (a >> (b & 63)) + (a < b) + (a <= b) * 5 + (a - b) / 7;
}
static int ops32(int a, int b) {
    int r = a + b;
    r = r * a - b; r += a / b; r -= a % b; r ^= a << 3; r += a >> 2; r += (a < b) + (a == b);
    r += idf(a) + b; r += a - idf(b);
    return r;
}
static unsigned ops32u(unsigned a, unsigned b) { return a / b + a % b + (a - b) + (a >> 3) + (a < b); }
static int ops8(signed char a, unsigned char b, short c, unsigned short d) {
    return a + b - c * d + (a < c) + (b > d) + a / 3 + d % 7;
}
int main(void) {
    long mem[2] = {-7, 1234567};
    long vals[] = {-9223372036854775807L - 1, -100, -1, 0, 1, 3, 77, 2147483647L, 2147483648L, 9223372036854775807L};
    unsigned long acc = 0;
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 10; j++) {
            long a = vals[i], b = vals[j];
            if (b == 0 || (b == -1 && a == -9223372036854775807L - 1)) continue;
            acc = acc * 31 + (unsigned long)ops64(a, b, mem);
            acc = acc * 31 + opsu((unsigned long)a, (unsigned long)b);
            int ia = (int)a, ib = (int)b;
            if (ib != 0 && !(ib == -1 && ia == -2147483647 - 1)) acc = acc * 31 + (unsigned)ops32(ia, ib);
            if ((unsigned)b) acc = acc * 31 + ops32u((unsigned)a, (unsigned)b);
            acc = acc * 31 + (unsigned)ops8((signed char)a, (unsigned char)b, (short)a, (unsigned short)b);
        }
    printf("%lu\n", acc);
    return 0;
}
