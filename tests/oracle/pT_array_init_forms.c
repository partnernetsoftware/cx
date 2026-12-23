/* Array initializers by storage: strings in their own braces, designated rows
 * of static and file-scope arrays, and open first sizes. */
#include <stdio.h>
static const char *names[2][3] = { [1] = { "x", [2] = "z" } };
static int grid[][4] = { { 1, 2, 3, 4 }, { 5 } };
static int flat[][4] = { { 1 }, { 2 }, { 3, 4, 5, 6 } };
int wide[3][2] = { [2] = { 7, 8 }, [0] = { [1] = 9 } };
float ratio[][2] = { { 1 }, { 2.5f, 3 } };
static char table[][4] = { "ab", { "cd" }, { 'e' } };
static char word[] = { "abc" };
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
    printf("| %d\n", n);
}
static void local(void) {
    char a[8] = { "abc" };
    char b[] = { "abc" };
    char c[8] = { "abc", };
    char d[8] = { "abc" "de" };
    char e[2][4] = { { "ab" }, { "cd" } };
    unsigned char f[4] = { "xyz" };
    struct { char m[8]; int k; } g = { { "ab" }, 7 };
    struct { float m[4]; int k; } h = { { [0 ... 1] = 1.5f, [3] = 2 }, 5 };
    text(a, (int)sizeof a); text(b, (int)sizeof b); text(c, (int)sizeof c); text(d, (int)sizeof d);
    text(e[0], 4); text(e[1], 4);
    printf("%d %d %d %d\n", f[0], f[1], f[2], f[3]);
    text(g.m, 8);
    printf("%d %.1f %.1f %.1f %.1f %d\n", g.k, h.m[0], h.m[1], h.m[2], h.m[3], h.k);
}
static void statics(void) {
    static int a[2][2] = { [1] = { [1] = 5 } };
    static int b[3][2] = { [1] = { 5, 6 }, { 7 } };
    static double c[2][2] = { [1] = { 1.5, 2 } };
    static const char *d[2][2] = { [1] = { [1] = "w" } };
    static char g[8] = { "abc" };
    static char h[] = { "abcd" };
    ints(a[0], 2); ints(a[1], 2); ints(b[1], 2); ints(b[2], 2);
    printf("%.1f %.1f %.1f %d %s\n", c[0][0], c[1][0], c[1][1], d[1][0] == 0, d[1][1]);
    text(g, (int)sizeof g); text(h, (int)sizeof h);
}
int main(void) {
    int i;
    printf("%d\n", dirty());
    local();
    statics();
    printf("%d %s %d %s\n", names[0][0] == 0, names[1][0], names[1][1] == 0, names[1][2]);
    printf("%d %d\n", (int)sizeof grid, (int)sizeof flat);
    for (i = 0; i < 2; i++) ints(grid[i], 4);
    for (i = 0; i < 3; i++) { ints(flat[i], 4); ints(wide[i], 2); text(table[i], 4); }
    printf("%.1f %.1f %.1f %.1f %d\n", ratio[0][0], ratio[0][1], ratio[1][0], ratio[1][1], (int)sizeof ratio);
    text(word, (int)sizeof word);
    return 0;
}
