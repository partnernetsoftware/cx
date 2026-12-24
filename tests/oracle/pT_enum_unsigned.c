/* GCC: an enumeration without a negative enumerator is unsigned int, one with a negative enumerator is int.
 * The enumerators themselves are int. */
#include <stdarg.h>
#include <stdio.h>

enum plain { P0, P1, P5 = 5 };
enum minus { M1 = -1, M0, M3 = 3 };
enum large { L0, LMAX = 4294967295u };
typedef enum { T0, T1 } alias;
enum late;
static long long through(enum late *p);
static int below(enum late);

struct rec {
    enum plain e;
    enum minus s;
    enum plain bits : 3;
    enum minus sbits : 3;
    enum plain arr[2];
};
static enum plain g_e = -1;
static enum minus g_s = -1;
static struct rec g_r = {-2, -2, 7, -1, {-3, 3}};
static enum plain g_a[3] = {-1, P5, -5};
static alias g_t = -1;

static long long widen(enum plain e) { return e; }
static long long widen_s(enum minus e) { return e; }
static enum plain give(int v) { return v; }
static enum minus give_s(int v) { return v; }
static long long rest(int n, ...) {
    va_list ap;
    long long r = 0;
    va_start(ap, n);
    while (n-- > 0) r = r * 3 + va_arg(ap, unsigned);
    r += va_arg(ap, enum minus);
    va_end(ap);
    return r;
}
static int pick(enum plain e) {
    switch (e) {
    case -1: return 1;
    case P5: return 2;
    case -3: return 3;
    default: return 4;
    }
}
static int pick_s(enum minus e) {
    switch (e) {
    case M1: return 1;
    case M3: return 2;
    default: return 3;
    }
}
#define KIND(x) _Generic((x), unsigned: "unsigned", int: "int", default: "other")

enum late { Z0 = 0, Z9 = 9 };
static long long through(enum late *p) { return *p; }
static int below(enum late e) { return e < 0; }
int main(void) {
    enum plain x = -1, *px = &x;
    enum minus y = -1, *py = &y;
    enum large z = -1;
    static enum plain st = -7;
    alias t = -1;
    int one = 1, minus = -1;
    printf("%d %d %d %d %d\n", x < 0, y < 0, z < 0, t < 0, g_t < 0);
    printf("%d %d %d %d\n", x == -1, y == -1, x > 0, y > 0);
    printf("%lld %lld %lld\n", (long long)x, (long long)y, (long long)z);
    printf("%lld %lld\n", (long long)(x >> 4), (long long)(y >> 4));
    printf("%lld %lld %lld\n", (long long)(x / 2), (long long)(y / 2), (long long)(x % 10));
    printf("%lld %lld\n", (long long)(one ? x : minus), (long long)(one ? minus : x));
    printf("%lld %lld\n", (long long)(one ? y : minus), (long long)(-one * P1));
    printf("%lld %lld %lld\n", (long long)*px, (long long)*py, (long long)st);
    printf("%lld %lld %lld\n", (long long)g_e, (long long)g_s, (long long)(g_a[0] / 2 + g_a[2] / 4));
    printf("%lld %lld %d %d %lld %d\n", (long long)g_r.e, (long long)g_r.s, g_r.bits, g_r.sbits,
           (long long)g_r.arr[0], g_r.arr[1] < 0);
    printf("%d %d %d\n", g_r.bits - 8 < 0, g_r.sbits < 0, g_r.e < 0);
    printf("%lld %lld\n", widen(-1), widen_s(-1));
    printf("%lld %lld\n", (long long)give(-1), (long long)give_s(-1));
    printf("%lld\n", rest(2, x, P1, y));
    printf("%d %d %d %d\n", pick(-1), pick(P5), pick(-3), pick(0));
    printf("%d %d %d\n", pick_s(-1), pick_s(3), pick_s(0));
    printf("%s %s %s %s %s\n", KIND(x), KIND(y), KIND(z), KIND(P1), KIND(t));
    printf("%s %s\n", KIND(+x), KIND(x + 1));
    printf("%d %d %d\n", P0 - 1 < 0, M1 < 0, (enum plain)-1 < 0);
    printf("%.1f %.1f\n", (double)x, (double)y);
    enum late w = -1;
    printf("%lld %d\n", through(&w), below(-1));
    x = 0; x--; y = 0; y--;
    printf("%d %d\n", x > 0, y > 0);
    printf("%d %d\n", (enum plain)-1 < 0, (enum minus)-1 < 0);
    return 0;
}
