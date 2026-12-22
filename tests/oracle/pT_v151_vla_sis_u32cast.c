/* v0.5.151 regression test:
 * 1. x86_64 default VLA size must respect local/param shadowing of enum constants.
 * 2. x86_64 & arm64 default must not override user-defined S_ISREG..S_ISBLK functions.
 * 3. (unsigned)(L = a * b) and 7 other wide-assign forms must not suppress sign-extension. */
#include <stdio.h>

enum { N = 5 };

static int vla_param(int N) {
    int a[N];
    return (int)sizeof a;
}

static int vla_local(void) {
    int N = 3;
    int a[N];
    return (int)sizeof a;
}

static int S_ISREG(int m) { return m + 1; }
static int S_ISDIR(int m) { return m + 2; }
static int S_ISLNK(int m) { return m + 3; }
static int S_ISFIFO(int m) { return m + 4; }
static int S_ISSOCK(int m) { return m + 5; }
static int S_ISCHR(int m) { return m + 6; }
static int S_ISBLK(int m) { return m + 7; }

static void test_u32_assign(int a, int b) {
    static long G;
    long L = 1, x = 0, *p = &x, q = 0;
    struct { int z; long m; } s = { 0, 0 };
    unsigned r1 = (unsigned)(L = a * b);
    long v1 = L;
    unsigned r2 = (unsigned)(*p = a * b);
    long v2 = x;
    L = 1;
    unsigned r3 = (unsigned)(L += a * b);
    long v3 = L;
    L = 1;
    unsigned r4 = (unsigned)(L -= a * b);
    long v4 = L;
    unsigned r5 = (unsigned)(s.m = a * b);
    long v5 = s.m;
    unsigned r6 = (unsigned)(G = a * b);
    long v6 = G;
    unsigned r7 = (unsigned)(q = (L = a * b));
    long v7 = q;
    unsigned r8 = (unsigned)(q = 1, L = a * b);
    long v8 = L;
    printf("%u %ld %u %ld %u %ld %u %ld %u %ld %u %ld %u %ld %u %ld\n",
           r1, v1, r2, v2, r3, v3, r4, v4, r5, v5, r6, v6, r7, v7, r8, v8);
}

int main(void) {
    printf("vla %d %d\n", vla_param(2), vla_local());
    printf("sis %d %d %d %d %d %d %d\n",
           S_ISREG(4), S_ISDIR(4), S_ISLNK(4), S_ISFIFO(4),
           S_ISSOCK(4), S_ISCHR(4), S_ISBLK(4));
    test_u32_assign(-3, 5);
    return 0;
}
