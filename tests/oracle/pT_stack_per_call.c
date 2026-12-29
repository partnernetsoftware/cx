/* The stack that one call takes, as the distance between the locals of nested calls.  A function that prints, scans or
 * calls a variadic function through a pointer on a path that is not taken needs no more than one that does not: the
 * workspace of the formatter is not part of its frame. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEPTH 64
static unsigned long top, low;
static volatile int zero;
static char text[128];

static void mark(int n, void *at) {
    if (n == DEPTH) top = (unsigned long)at;
    if (!n) low = (unsigned long)at;
}

static int count(const char *format, ...) {
    va_list list;
    va_start(list, format);
    int n = va_arg(list, int);
    va_end(list);
    return n + format[0];
}
static int (*volatile counter)(const char *, ...) = count;

#define NEST(name, cold) \
    static int name(int n) { \
        int here = n; \
        mark(n, &here); \
        if (zero) { cold; } \
        return n ? name(n - 1) + here - n : 0; \
    }
NEST(plain, here++)
NEST(prints, printf("%d %s\n", n, text))
NEST(formats, snprintf(text, sizeof text, "%d %.3f", n, n / 3.0))
NEST(scans, sscanf(text, "%d", &here))
NEST(writes, puts(text))
NEST(number, here += (int)strtol(text, 0, 10))
NEST(pointer, here += counter("a", n, 2))

/* the workspace of a call that was made is given back before the next call */
static int after(int n) {
    int here = n;
    mark(n, &here);
    snprintf(text, sizeof text, "%d", n);
    return n ? after(n - 1) + here - n : text[0];
}

static int four(int n, const char *s, int a, int b) {
    int here = n;
    mark(n, &here);
    return n ? four(n - 1, s, a + 1, b) + here - n : a - DEPTH + b + s[0];
}
static int eight(int n, int a, int b, int c, int d, int e, int f, int g) {
    int here = n;
    mark(n, &here);
    return n ? eight(n - 1, b, c, d, e, f, g, a) + here - n : a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g;
}
/* the arguments that wait are used after the inner calls */
static int mixed(int n, int a, int b, int c, int d) {
    return n ? mixed(n - 1, mixed(0, a, b, c, d), b + 1, mixed(0, 1, 2, 3, a & 3), c) % 1000 : a + 10 * b + 100 * c + 1000 * d;
}

/* objects between the arguments that wait */
static int gaps(int a, const int *b, int c, const char *d, int e, const int *f, int g) {
    return a + 10 * b[1] + 100 * c + d[2] + 1000 * e + 10000 * f[2] + 100000 * g;
}

struct R { long a, b, c; };
static struct R record(int i) {
    struct R r = {i, i + 1, i + 2};
    return r;
}
static long records(int a, int b, struct R r, int c, struct R s, int d) {
    return a + 10 * b + 100 * r.c + 1000 * c + 10000 * s.b + 100000 * d;
}

/* an aligned object keeps its alignment at every depth */
static int aligned(int n);
static int uneven(int n) {
    char odd[8];
    memset(odd, n, sizeof odd);
    return (n ? aligned(n - 1) : 0) + odd[0] - odd[7];
}
static int aligned(int n) {
    _Alignas(64) char block[64];
    memset(block, n, sizeof block);
    return (int)((unsigned long)block & 63) + (n ? uneven(n - 1) : 0) + block[63] - block[0];
}

static void show(const char *name, int value, unsigned long most) {
    unsigned long each = (top - low) / DEPTH;
#ifdef SHOW
    printf("%s %lu\n", name, each);
#endif
    printf("%s value=%d %s\n", name, value, each && each <= most ? "small" : "LARGE");
}

int main(void) {
    show("plain", plain(DEPTH), 128);
    show("prints", prints(DEPTH), 192);
    show("formats", formats(DEPTH), 192);
    show("scans", scans(DEPTH), 192);
    show("writes", writes(DEPTH), 192);
    show("number", number(DEPTH), 192);
    show("pointer", pointer(DEPTH), 192);
    show("after", after(DEPTH), 192);
    show("four", four(DEPTH, "x", 0, 2), 120);
    show("eight", eight(DEPTH, 1, 2, 3, 4, 5, 6, 7), 192);
    printf("records=%ld\n", records(1, 2, record(3), 4, record(5), 6));
    printf("mixed=%d aligned=%d gaps=%d\n", mixed(9, 1, 2, 3, 4), aligned(20),
           gaps(1, (int[]){1, 2, 3}, 3, (char[]){"abc"}, 4, (int[]){4, 5, 6}, 7));
    return 0;
}
