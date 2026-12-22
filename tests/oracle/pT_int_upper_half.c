/* A 32-bit object is read as 32 bits everywhere, whatever the rest of its stack slot holds:
 * a store through int * must not be seen as a 64-bit value by x++ / x--, and parameters behave alike. */
#include <stdio.h>

static void set(int *p, int v) { *p = v; }
static void uset(unsigned *p, unsigned v) { *p = v; }
static long long wide(long long v) { return v; }
static double real(double v) { return v * 2; }

static long long post_local(int v) {
    int x = v < 0 ? 1 : -1;
    set(&x, v);
    long long r = x++;
    return r * 10 + x;
}

static long long down_local(int v) {
    int x = v < 0 ? 1 : -1;
    set(&x, v);
    long long r = x--;
    return r * 10 + x;
}

static int taken(int v) {
    int x = -1;
    set(&x, v);
    if (x++) return 1;
    return 0;
}

static int pick(int v) {
    int x = v < 0 ? 1 : -1;
    set(&x, v);
    switch (x++) {
    case -3: return 1;
    case 0: return 2;
    case 5: return 3;
    }
    return 4;
}

static int upick(unsigned x) {
    switch (x++) {
    case 4294967293u: return 1;
    case 5: return 2;
    }
    return 3;
}

static long long upost(unsigned v) {
    unsigned x = 1;
    uset(&x, v);
    long long r = x--;
    return r + x;
}

static int g_int = -1, g_next = 77;
static unsigned g_uns = 4294967295u;

static int file_scope(int v) {
    int hit = 0;
    g_int = v < 0 ? 1 : -1;
    set(&g_int, v);
    if (g_int++) hit = 1;
    set(&g_int, v);
    switch (g_int--) {
    case -3: hit += 10; break;
    case 0: hit += 20; break;
    default: hit += 30;
    }
    set(&g_int, 3);
    while (g_int--) if ((hit += 100) > 2000) break;
    return hit + g_int + g_next;
}

static long long block_static(int v) {
    static int s = -1, next = 5;
    s = v < 0 ? 1 : -1;
    set(&s, v);
    long long r = wide(s++);
    if (s--) r += 1000;
    return r * 10 + next;
}

static long long six(int a, unsigned b, int c, unsigned d, int e, int f, int g) {
    long long r = a++;
    r = r * 3 + b++;
    r = r * 3 + c--;
    r = r * 3 + d--;
    r = r * 3 + wide(e++);
    r = r * 3 + (long long)real(f++);
    r = r * 3 + g++;
    return r + a + b + c + d + e + f + g;
}

static int walk(int n, int step) {
    int seen = 0;
    while (n-- > 0 && seen < 50) seen += step;
    return seen * 100 + n;
}

int main(void) {
    static const int v[] = { 5, -3, 0, 1, -2147483647, 2147483646 };
    for (int i = 0; i < 6; i++)
        printf("%lld %lld %d %d %lld %lld\n", post_local(v[i]), down_local(v[i]), taken(v[i]), pick(v[i]),
               six(v[i] / 2, 4000000000u, -7, 3000000000u, v[i], -(v[i] / 2), 9), wide(walk(v[i] % 7, 2)));
    for (int i = 0; i < 6; i++) printf("%d %lld\n", file_scope(v[i]), block_static(v[i]));
    uset(&g_uns, 0);
    int used = 0;
    if (g_uns++) used = 1;
    printf("%d %u\n", used, g_uns);
    printf("%d %d %d %lld\n", upick(4294967293u), upick(5), upick(0), upost(4000000000u));
    return 0;
}
