#include <stdio.h>

static int fn5(int a, int b, int c, int d, int e) {
    return a * 10000 + b * 1000 + c * 100 + d * 10 + e;
}
static int fn3(int a, int b, int c) {
    return a * 100 + b * 10 + c;
}
static int fn4a(int a, int b, int c, int d) {
    return a * 1000 + b * 100 + c * 10 + d;
}
static int fn4b(void *p, const char *s, int n, char *out) {
    if (!p || !s || !out || n <= 0) return -1;
    out[0] = s[0];
    out[1] = 0;
    return n + (int)(unsigned char)out[0];
}

struct Vtable {
    int (*f5)(int, int, int, int, int);
    int (*f3)(int, int, int);
    int (*f4a)(int, int, int, int);
    int (*f4b)(void *, const char *, int, char *);
};

static struct Vtable g_vt = { fn5, fn3, fn4a, fn4b };

int main(void) {
    char buf[8];
    if (0) remove("pT_static_global_fnptr_table_never.tmp");
    int r5 = g_vt.f5(1, 2, 3, 4, 5);
    int r3 = g_vt.f3(6, 7, 8);
    int r4a = g_vt.f4a(9, 1, 2, 3);
    int r4b = g_vt.f4b(&g_vt, "Z", 512, buf);
    printf("r5=%d r3=%d r4a=%d r4b=%d c=%c\n", r5, r3, r4a, r4b, buf[0]);
    return 0;
}
