/* Initialized locals of one function that together, or alone, need more than the 4 KiB expression frame: arrays
 * whose bound comes from the initializer, records, unions, strings, blocks and loops that initialize again at each
 * entry, hundreds of scalars, and calls, formats and helpers whose temporaries come after a full frame. */
#include <stdio.h>
#include <string.h>
#include <setjmp.h>
#include <stddef.h>

#define T8(x) x, x + 1, x + 2, x + 3, x + 4, x + 5, x + 6, x + 7
#define T64(x) T8(x), T8(x + 8), T8(x + 16), T8(x + 24), T8(x + 32), T8(x + 40), T8(x + 48), T8(x + 56)
#define T512(x) T64(x), T64(x + 64), T64(x + 128), T64(x + 192), T64(x + 256), T64(x + 320), T64(x + 384), T64(x + 448)
#define R4(x) {x, "xy", x}, {2, {x & 7}}, {x + 1, {1, 2, 3}, x * 3LL}, {0}
#define R32(x) R4(x), R4(x), R4(x), R4(x), R4(x), R4(x), R4(x), R4(x)
#define S64 "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ,;"
#define S512 S64 S64 S64 S64 S64 S64 S64 S64
#define S4096 S512 S512 S512 S512 S512 S512 S512 S512

typedef struct { short a; char c[3]; long long b; } Small;
typedef struct { int id; Small s[300]; float f; } Big;
typedef union { signed char c[5000]; unsigned short h[2500]; } Uni;

static int calls;
static int tick(int k) { calls++; return k; }

static void arrays(int k) {
    const double g[] = {T512(0.5), T64(k)};
    unsigned char bytes[] = {T512((unsigned char)1), [4200] = 200, 201};
    short sh[] = {[2100] = -5, T8(7)}, lo[] = {T512(-300)};
    char text[] = S4096 "tail\n", *p[] = {[600] = text, text + 1};
    wchar_t wide[] = L"wide \x263a";
    int pairs[][2] = {T512(0), T512(9), T512(k)};
    Small rec[] = {{1, "ab", 2}, R32(k), R32(1), R32(2), R32(3), R32(4), R32(5), R32(6), R32(7), {3, {4, 5, 6}, k}};
    double s = 0;
    for (size_t i = 0; i < sizeof g / sizeof *g; i++) s += g[i];
    printf("%d %.1f %d\n", (int)sizeof g, s, (int)sizeof bytes);
    printf("%d %d %d %d\n", bytes[511], bytes[4000], bytes[4200], bytes[4201]);
    printf("%d %d %d %d %d\n", (int)sizeof sh, sh[2100], sh[2108], lo[0], lo[511]);
    printf("%d %d %.8s %s", (int)sizeof text, (int)sizeof p, p[600], text + 4096);
    printf("%s", p[601] + 4095);
    printf("%d %x %d %d %d\n", (int)sizeof wide, (unsigned)wide[5], (int)sizeof pairs, pairs[767][1], pairs[300][0]);
    printf("%d %d %d %lld %lld\n", (int)(sizeof rec / sizeof *rec), rec[0].c[1], rec[256].c[2], rec[31].b, rec[257].b);
}

static int blocks(int n) {
    int t = 0;
    for (int i = 0; i < n; i++) {
        Big b = {i, {{(short)i, "z", 1}}};
        b.s[299].b += i * 2; b.f += 1.5f;
        Uni u = {.h = {(unsigned short)i, 65535}};
        u.h[2499] += 65535;
        int again[1200] = {i, tick(i)};
        if (i % 3 == 1) {
            Big c = b;
            c.s[0].a = -7;
            c.s[1] = c.s[299];
            t += c.s[0].a + (int)c.s[1].b + b.s[0].a + b.s[0].c[0];
            continue;
        }
        t += b.id + (int)b.s[299].b + (int)(b.f * 2) + u.c[4999] + u.h[0] + again[0] + again[1] + again[1199];
        b.s[298].a = 99; u.h[2498] = 99; again[1199] = 99; again[600]++;
        t += again[600];
    }
    return t;
}

#define V8(p) int p##0 = k, p##1 = p##0 + 1, p##2 = p##1 + 1; long long p##3 = p##2 * 2LL; unsigned char p##4 = (unsigned char)p##3; \
    double p##5 = p##4 / 2.0; float p##6 = (float)p##5; Small p##7 = {(short)p##2, {1, 2, (char)p##4}, p##3};
#define V64(p) V8(p##a) V8(p##b) V8(p##c) V8(p##d) V8(p##e) V8(p##f) V8(p##g) V8(p##h)
#define U8(p) (p##0 + p##1 + p##2 + p##3 + p##4 + p##5 + p##6 + p##7 .a + p##7 .c[2] + p##7 .b)
#define U64(p) (U8(p##a) + U8(p##b) + U8(p##c) + U8(p##d) + U8(p##e) + U8(p##f) + U8(p##g) + U8(p##h))

static int ten(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j) {
    return a - b * 2 + c * 3 - d * 4 + e * 5 - f * 6 + g * 7 - h * 8 + i * 9 - j * 10;
}
static double half(double x, float y, long long z) { return x / 2 + y + (double)z; }
static Small small(Small s, int k) { s.a = (short)(s.a + k); s.c[1] = 9; return s; }

static int scalars(int k, const char *fmt) {
    V64(a) V64(b) V64(c) V64(d) V64(e) V64(f) V64(g)
    int (*volatile tp)(int, int, int, int, int, int, int, int, int, int) = ten;
    unsigned char uc = 250; signed char sc = -3; unsigned short us = 65000; long long ll = -5000000000LL;
    int row[5] = {k, k + 1, k + 2, k + 3, k + 4}, n = k % 5 + 2;
    int vla[n][3];
    char buf[80];
    jmp_buf env;
    printf("%.1f %.1f\n", U64(a) + U64(b) + U64(c), U64(d) + U64(e) + U64(f) + U64(g));
    printf("%d %d\n", ten(k, 1, ten(1, 2, 3, 4, 5, 6, 7, 8, 9, k), 3, 4, tp(k, k, 1, 1, 2, 2, 3, 3, 4, 4), 6, 7, 8, 9),
           tp(uc, sc, us, row[1], row[k % 5], uc * 2, sc / 2, us % 7, uc > sc, (int)(ll / 1000000000)));
    vla[n - 1][2] = (row[k % 5] + (row[1] * (k + (uc - (sc * (us ^ (k << 2)))))));
    printf(fmt, vla[n - 1][2], half(k, 1.5f, ll), "text", (int)sizeof vla, uc, sc, us, ll);
    snprintf(buf, sizeof buf, fmt, 1, 2.5, "in a buffer", 3, 4, 5, 6, 7LL);
    puts(buf);
    int x = 0, y = 0;
    char word[16];
    printf("%d ", sscanf("12 abc 0x1f", "%d %15s %x", &x, word, (unsigned *)&y));
    printf("%d %s %d %*d|%-*s|%.*f\n", x, word, y, 6, k, 7, "ab", 3, 2.0 / 3);
    memcpy(buf, word, 4);
    printf("%s %d %d\n", buf, memcmp(buf, word, 4), strcmp(buf, "abd") < 0);
    Small s = small(small((Small){(short)k, {1, 2, 3}, ll}, 1), 2);
    printf("%d %d %lld\n", s.a, s.c[1], s.b);
    volatile int seen = 0;
    if (setjmp(env) == 0) { seen = 1; longjmp(env, 1 + seen); }
    uc += 10; sc *= 3; us += 1000; ll /= 3;
    printf("%d %d %d %d %lld\n", seen, uc, sc, us, ll);
    return n;
}

static int sum(const int *p, int n) { int s = 0; while (n--) s += *p++; return s; }

int main(void) {
    arrays(1000);
    arrays(3);
    int t = blocks(200);
    printf("%d %d\n", t, calls);
    printf("%d\n", scalars(7, "%d %.2f %s %d %d %d %d %lld\n"));
    printf("%d\n", scalars(-10 + 23, "%d|%.1f|%s|%d|%d|%d|%d|%lld\n"));
    int total = 0;
    for (int i = 0; i < 3; i++) {
        int *q = (int[]){T512(i), T512(i), T512(i), tick(i)};
        total += sum(q, 1537) + sum((int[]){tick(i), T512(i), T512(7), T64(i)}, 1089);
    }
    printf("%d\n", total);
    return 0;
}
