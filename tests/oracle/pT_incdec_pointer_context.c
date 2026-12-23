/* *++p and *--p use the width of what p points to whatever the statement before them computed: a store must
 * not touch the elements behind it and a load must not read them. */
#include <stdio.h>

static double real = 1.5;
static long long wide = 5;

static long long call_wide(long long x) { return x + 1; }
static double call_real(double x) { return x * 2; }

static void show(const char *name, const char *s) { printf("%s %s\n", name, s); }

static void param_store(char *q) {
    wide = wide + 1;
    *++q = 'P';
    real = real * 2;
    *++q = 'Q';
}

int main(void) {
    char a[12] = "abcdefghijk", *q = a;
    wide = wide + 1;
    *++q = 'X';
    show("wide", a);
    real = real * 2;
    *++q = 'Y';
    show("real", a);
    wide = call_wide(wide);
    *++q = 'Z';
    real = call_real(real);
    *--q = 'W';
    show("call", a);
    int four[4] = {1, 2, 3, 4}, *f = four;
    *++f = 7;
    *++q = 'V';
    show("int", a);
    param_store(a + 5);
    show("param", a);

    short half[5] = {1, 2, 3, 4, 5}, *h = half;
    wide = wide + 1;
    *++h = -9;
    printf("%d %d %d %d %d\n", half[0], half[1], half[2], half[3], half[4]);
    real = real + 1;
    f = four;
    *++f = 8;
    printf("%d %d %d %d\n", four[0], four[1], four[2], four[3]);
    float low[4] = {1, 2, 3, 4}, *l = low;
    wide = wide + 1;
    *++l = 9;
    printf("%g %g %g %g\n", low[0], low[1], low[2], low[3]);

    const char *s = "hello";
    real = real * 2;
    char c = *++s;
    real = real * 2;
    int k = *++s;
    wide = wide + 1;
    char d = *--s;
    printf("%d %d %d\n", c, k, d);
    char copy[8] = "-------", *to = copy;
    const char *from = "?copy";
    wide = wide + 1;
    while ((*++to = *++from)) {}
    printf("%s %c\n", copy, copy[6]);
    printf("%g %lld\n", real, wide);
    return 0;
}
