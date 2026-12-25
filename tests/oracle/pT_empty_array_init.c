/* GNU empty initializers: "{}" completes an array with no elements and leaves out a flexible array member. */
#include <stdio.h>

struct flex { int n; int d[]; };
struct flexc { short n; char pad; char d[]; };
struct zero { int n; long long d[0]; };
struct item { int a; double b; };

int g_empty[] = {};
static struct item g_items[] = {};
static struct flex g_flex = {1, {}};
struct flexc g_flexc = {.n = 2, .pad = 'p', .d = {}};
struct zero g_zero = {5, {}};
struct flex g_only = {3};
int guard = 42;

#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))

int main(void) {
    int before = 1;
    int l[] = {};
    char c[] = {};
    struct item it[] = {};
    int rows[][3] = {};
    static long long s[] = {};
    static struct flex sf = {6, {}};
    struct zero lz = {7, {}};
    int after = 2;
    printf("%d %d %d %d %d\n", (int)sizeof l, (int)sizeof c, (int)sizeof it, (int)sizeof rows, (int)sizeof s);
    printf("%d %d\n", (int)sizeof g_empty, (int)sizeof g_items);
    printf("%d %d %d\n", COUNT(l), COUNT(g_items), (int)sizeof(int[]){});
    for (int i = 0; i < COUNT(g_items); i++) guard += g_items[i].a;
    for (int *p = l; p < l + COUNT(l); p++) guard++;
    printf("%d %d %d %d\n", g_flex.n, g_flexc.n, g_flexc.pad, g_only.n);
    printf("%lld %d %d %d\n", (long long)g_zero.n, sf.n, lz.n, guard);
    printf("%d %d %d\n", (int)sizeof g_flex, (int)sizeof g_flexc, (int)sizeof lz);
    l + 0 == l ? before++ : after++;
    printf("%d %d\n", before, after);
    return 0;
}
