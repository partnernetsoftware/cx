/* Rows of automatic two-dimensional arrays: a braced row starts a new row even
 * when the one before it is short, and a string fills one character row. */
#include <stdio.h>
#include <string.h>
struct Text { char head; char name[2][8]; int tail; };
struct Rows { int m[2][3]; double d[2][2]; };
static int dirty(void) {
    volatile unsigned char fill[1024];
    int i;
    for (i = 0; i < 1024; i++) fill[i] = (unsigned char)(i * 7 + 1);
    return fill[1023];
}
static void ints(const int *p, int n) {
    int i;
    for (i = 0; i < n; i++) printf("%d ", p[i]);
    printf("\n");
}
static void text(const char *p, int n) {
    int i;
    for (i = 0; i < n; i++) printf("%d ", p[i]);
    printf("\n");
}
static void plain(int k) {
    int a[2][2] = { { 1 }, { 5 } };
    int b[3][3] = { { 1, 2 }, { k }, { 0, 0, k + 1 } };
    int c[2][3] = { [1] = { 5 } };
    int d[][3] = { { k }, { 4, 5 } };
    double e[2][2] = { { 1.5 }, { k } };
    double f[][2] = { { 0.5 }, { 2.5 } };
    const char *g[2][2] = { { "x" }, { "y" } };
    char h[3][4] = { { "ab" }, { 65, 66 }, "wxy" };
    ints(a[0], 4); ints(b[0], 9); ints(c[0], 6); ints(d[0], 6);
    printf("%.1f %.1f %.1f %.1f %.1f %.1f\n", e[0][0], e[0][1], e[1][0], e[1][1], f[0][1], f[1][0]);
    printf("%s %d %s %d\n", g[0][0], g[0][1] == 0, g[1][0], g[1][1] == 0);
    text(h[0], 12);
}
static void records(int k) {
    struct Text t = { 9, { "ab", "cd" }, 7 };
    struct Text u[2] = { { 1, { { "one" } }, 2 }, { 3, { "two", { 'x', 'y' } }, k } };
    struct Text v = { .head = 0, .name = { [1] = "last" }, .tail = 5 };
    struct Rows r = { { { 1 }, { k, 6 } }, { { 1.5 }, { 2 } } };
    text(t.name[0], 16); text(u[0].name[0], 16); text(u[1].name[0], 16); text(v.name[0], 16);
    printf("%d %d %d %d %d\n", t.head, t.tail, u[0].tail, u[1].tail, v.tail);
    ints(r.m[0], 6);
    printf("%.1f %.1f %.1f %.1f %d\n", r.d[0][0], r.d[0][1], r.d[1][0], r.d[1][1], (int)strlen(t.name[1]));
}
int main(void) {
    printf("%d\n", dirty()); plain(8);
    printf("%d\n", dirty()); records(4);
    return 0;
}
