/* Strings that fill the rows of a character array member of a static record. */
#include <stdio.h>
struct Row { char n[3][4]; int t; };
static const struct Row file = { { "ab", { "cd" }, "wxyz" }, 7 };
static struct { unsigned char m[2][3]; } flat = { { "a", "b\n" } };
static void show(const char *p, int n) {
    int i;
    for (i = 0; i < n; i++) printf("%d ", p[i]);
    printf("\n");
}
int main(void) {
    static struct { char n[2][8]; } h = { { "ab", "cd" } };
    static struct Row picked = { { [1] = "xy", { 65, 66 } }, 5 };
    static struct Row list[2] = { { { "one" }, 1 }, { { "two", "2" }, 2 } };
    show(file.n[0], 12); show((const char *)flat.m[0], 6); show(h.n[0], 16); show(picked.n[0], 12);
    show(list[0].n[0], 12); show(list[1].n[0], 12);
    printf("%d %d %d %d\n", file.t, picked.t, list[0].t, list[1].t);
    h.n[1][0] = 'C';
    printf("%s %s\n", h.n[0], h.n[1]);
    return 0;
}
