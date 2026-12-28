/* Elements for a flexible array member of a static object (GNU C). */
#include <stdio.h>
struct wchar { char *data; char mem[]; };
struct wint { int data; int mem[]; };
struct ptrs { short n; const char *s[]; };
struct pair { int a, b; };
struct pairs { char n; struct pair p[]; };
struct words { long k; unsigned short w[]; };
int before = 11;
static struct wchar u = {"x", {1, 2, 3}};
struct wint after_ = {2, {5, 6, 7, 8}};
int next = 12;
struct ptrs names = {3, {"one", "two", "three"}};
static struct pairs pp = {2, {{1, 2}, {.b = 4, .a = 3}}};
struct wchar text = {.mem = "abcdefghij", .data = "y"};
struct words late = {.w = {[3] = 9, 10}, .k = 4};
struct wint none = {1, {}};
struct wint less = {1};
static const struct wint fixed = {9, {-1, -2}};
struct wint *at = &after_;
int zeros[4];
int main(void) {
    static struct wchar q = {"bugs", {'c', 'd'}};
    static struct ptrs in = {.n = 1, .s = {"in"}};
    static int guard = 77;
    printf("%d %d %d %s\n", u.mem[0], u.mem[1], u.mem[2], u.data);
    for (int i = 0; i < 4; i++) printf("%d ", at->mem[i]);
    for (int i = 0; i < names.n; i++) printf("%s ", names.s[i]);
    for (int i = 0; i < pp.n; i++) printf("%d,%d ", pp.p[i].a, pp.p[i].b);
    for (int i = 0; i < 5; i++) printf("%d ", late.w[i]);
    printf("\n%s %s %d %d %d %d\n", text.mem, text.data, none.data, less.data, fixed.mem[0], fixed.mem[1]);
    printf("%s %c%c %s %d %d %d %d\n", q.data, q.mem[0], q.mem[1], in.s[0], guard, before, next, zeros[0] + zeros[3]);
    printf("%d %d %d %d %d\n", (int)sizeof u, (int)sizeof after_, (int)sizeof names, (int)sizeof pp, (int)sizeof late);
    after_.mem[3] = 80;
    printf("%d %d\n", at->mem[3], next);
    return 0;
}
