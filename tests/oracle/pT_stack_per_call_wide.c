/* pT_stack_per_call.c for long double: neither its arithmetic nor its text takes the workspace of a helper into the
 * frame of the function. */
#include <stdio.h>

#define DEPTH 64
static unsigned long top, low;
static volatile int zero;
static char text[128];
static long double wide = 1.5L;

static void mark(int n, void *at) {
    if (n == DEPTH) top = (unsigned long)at;
    if (!n) low = (unsigned long)at;
}

#define NEST(name, work) \
    static int name(int n) { \
        int here = n; \
        mark(n, &here); \
        work; \
        return n ? name(n - 1) + here - n : 0; \
    }
NEST(cold_text, if (zero) snprintf(text, sizeof text, "%Lf", wide))
NEST(cold_math, if (zero) wide = wide * n + 1)
NEST(warm_text, snprintf(text, sizeof text, "%.2Lf %d", wide, n))
NEST(warm_math, if (wide < 1000) wide = wide * 2 + n)

static void show(const char *name, int value) {
    unsigned long each = (top - low) / DEPTH;
    printf("%s value=%d %s\n", name, value, each && each <= 256 ? "small" : "LARGE");
}

int main(void) {
    show("cold_text", cold_text(DEPTH));
    show("cold_math", cold_math(DEPTH));
    show("warm_text", warm_text(DEPTH));
    puts(text);
    show("warm_math", warm_math(DEPTH));
    printf("%.1Lf\n", wide);
    return 0;
}
