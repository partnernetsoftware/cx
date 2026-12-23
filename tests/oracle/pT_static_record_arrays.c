/* Array members of static records: strings, addresses, functions, floating
 * values and short rows, in a block and at file scope. */
#include <stdio.h>
typedef int (*Fn)(void);
struct Cmd { int n; const char *argv[4]; };
struct Num { char head; int m[2][2]; double d[2]; int tail; };
struct Ops { Fn f[3]; int *at[2]; };
static int base[3] = { 40, 41, 42 };
static int one(void) { return 11; }
static int two(void) { return 22; }
static struct Num outer = { 9, { { 1 }, { 5 } }, { 1.5 }, 77 };
static void num(const struct Num *n) {
    printf("%d %d %d %d %d %.2f %.2f %d\n", n->head, n->m[0][0], n->m[0][1], n->m[1][0], n->m[1][1], n->d[0], n->d[1], n->tail);
}
static int next(void) {
    static struct Cmd c = { 1, { "x", "y" } };
    c.argv[c.n + 1] = c.argv[0];
    return c.n++ * 10 + (c.argv[2] != 0);
}
int main(void) {
    static const struct Cmd c = { 1, { "x", "yy" } };
    static struct Cmd list[2] = { { 1, { "a", "b" } }, { 2, { "c" } } };
    static struct Cmd pick = { .argv = { [2] = "two", "three" }, .n = 3 };
    static struct Num inner = { 9, { { 1 }, { 5 } }, { 1.5, -2 }, 77 };
    static struct Ops ops = { { one, two }, { base, base + 2 } };
    printf("%d %s %s %d\n", c.n, c.argv[0], c.argv[1], c.argv[2] == 0);
    printf("%s %s %s %d\n", list[0].argv[0], list[0].argv[1], list[1].argv[0], list[1].argv[1] == 0);
    printf("%d %d %s %s\n", pick.n, pick.argv[0] == 0, pick.argv[2], pick.argv[3]);
    num(&outer); num(&inner);
    printf("%d %d %d %d %d\n", ops.f[0](), ops.f[1](), ops.f[2] == 0, *ops.at[0], *ops.at[1]);
    printf("%d", next()); printf(" %d\n", next());
    return 0;
}
